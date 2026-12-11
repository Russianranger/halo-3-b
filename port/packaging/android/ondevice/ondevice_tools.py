#!/usr/bin/env python3
"""Helpers for building the Android port on the phone itself (see build-on-phone.sh). Standard library only.

  extract-xex SOURCE OUT       Copy default.xex from a retail Halo 3 ISO (XDVDFS) or an extracted disc folder.
                               Exit status 2 means SOURCE is readable but is not the Halo 3 game disc.
  pick-apk                     Read a GitHub releases listing on stdin and print shell assignments for the
                               official ARM64 APK, chosen the way the app's updater chooses it (Release.java).
  expected-sha256 SUMS NAME    Print NAME's SHA-256 from a SHA256SUMS-style file or a bare .sha256 file.
  odin-asset                   Read a GitHub release on stdin; print the URL of a Linux ARM64 Odin build, if any.
  repack APK LIB URL OUT       Put LIB in as lib/arm64-v8a/libhalo3.so, point assets/update-url.txt at URL, drop
                               the old signature, and align stored entries (16 KiB for native libraries).
  check-align APK              Fail unless the APK's stored entries are aligned the way Android needs.
"""
import json
import os
import re
import shlex
import struct
import sys
import zipfile

SECTOR = 2048
XDVDFS_MAGIC = b"MICROSOFT*XBOX*MEDIA"
# The partition offsets port/tools/xiso knows: raw XISO, XGD2 (retail Halo 3 / Redump), XGD3, original Xbox.
PARTITION_OFFSETS = (0x00000000, 0x0FD90000, 0x02080000, 0x18300000)
ATTR_DIRECTORY = 0x10
HALO3_TITLE_ID = 0x4D5307E6
XEX_EXECUTION_INFO = 0x00040006

NATIVE_LIB = "lib/arm64-v8a/libhalo3.so"
UPDATE_URL_ASSET = "assets/update-url.txt"
LIB_ALIGN = 16384      # zipalign -P 16, as port/packaging/android/package.sh aligns native libraries
STORED_ALIGN = 4
ALIGN_EXTRA_ID = 0xD935  # zipalign's alignment extra field
SIGNATURE_FILE = re.compile(r"META-INF/(MANIFEST\.MF|[^/]+\.(SF|RSA|DSA|EC))", re.IGNORECASE)
APK_ASSET = re.compile(r"halo3-[a-z0-9._-]+\.apk")


class NotHalo3(Exception):
    pass


def fail(message, status=1):
    sys.stderr.write(f"ondevice_tools: {message}\n")
    sys.exit(status)


# ---- default.xex from the disc ---------------------------------------------------------------------------------

def find_partition(iso):
    for base in PARTITION_OFFSETS:
        iso.seek(base + 32 * SECTOR)
        header = iso.read(SECTOR)
        if len(header) == SECTOR and header[:20] == XDVDFS_MAGIC and header[0x7EC:0x7EC + 20] == XDVDFS_MAGIC:
            root_sector, root_size = struct.unpack_from("<II", header, 0x14)
            return base, root_sector, root_size
    return None


def read_table(iso, base, sector, size):
    if not 0 < size <= 64 << 20:
        raise NotHalo3(f"unreadable directory (size {size})")
    iso.seek(base + sector * SECTOR)
    table = iso.read(size)
    if len(table) != size:
        raise NotHalo3("the image is truncated")
    return table


def find_entry(table, wanted):
    """Find `wanted` (case-insensitive) in an XDVDFS directory table, a binary tree of 4-byte-aligned entries."""
    wanted = wanted.lower()
    pending, seen = [0], set()
    while pending:
        offset = pending.pop()
        if offset in seen or offset + 14 > len(table):
            continue
        seen.add(offset)
        if table[offset] == 0xFF and table[offset + 1] == 0xFF:
            continue
        left, right, sector, size, attributes, name_length = struct.unpack_from("<HHIIBB", table, offset)
        name = table[offset + 14:offset + 14 + name_length].decode("latin-1")
        if name.lower() == wanted:
            return sector, size, attributes
        pending.extend(child * 4 for child in (left, right) if child)
    return None


def copy_exact(src, dst, size):
    remaining = size
    while remaining:
        chunk = src.read(min(remaining, 4 << 20))
        if not chunk:
            raise NotHalo3("the image ends inside default.xex")
        dst.write(chunk)
        remaining -= len(chunk)


def xex_title_id(path):
    with open(path, "rb") as xex:
        header = xex.read(24)
        if len(header) < 24 or header[:4] != b"XEX2":
            return None
        count = min(struct.unpack_from(">I", header, 20)[0], 256)
        headers = xex.read(8 * count)
        for index in range(len(headers) // 8):
            key, value = struct.unpack_from(">II", headers, 8 * index)
            if key == XEX_EXECUTION_INFO:
                xex.seek(value + 12)
                title = xex.read(4)
                return struct.unpack(">I", title)[0] if len(title) == 4 else None
    return None


def extract_xex(source, out):
    tmp = out + ".part"
    try:
        if os.path.isdir(source):
            names = {name.lower(): name for name in os.listdir(source)}
            if "default.xex" not in names:
                raise NotHalo3("the folder has no default.xex")
            path = os.path.join(source, names["default.xex"])
            with open(path, "rb") as src, open(tmp, "wb") as dst:
                copy_exact(src, dst, os.path.getsize(path))
        else:
            with open(source, "rb") as iso:
                partition = find_partition(iso)
                if not partition:
                    raise NotHalo3("not an Xbox 360 disc image")
                base, root_sector, root_size = partition
                root = read_table(iso, base, root_sector, root_size)
                # The app's own disc import requires maps/005_intro.map: it tells the Halo 3 game disc apart from
                # the ODST multiplayer disc, whose default.xex is a different build.
                maps = find_entry(root, "maps")
                if not maps or not maps[2] & ATTR_DIRECTORY:
                    raise NotHalo3("no maps folder")
                if not find_entry(read_table(iso, base, maps[0], maps[1]), "005_intro.map"):
                    raise NotHalo3("no campaign maps (the ODST multiplayer disc won't work; use the Halo 3 disc)")
                xex = find_entry(root, "default.xex")
                if not xex or xex[2] & ATTR_DIRECTORY:
                    raise NotHalo3("no default.xex")
                iso.seek(base + xex[0] * SECTOR)
                with open(tmp, "wb") as dst:
                    copy_exact(iso, dst, xex[1])
        with open(tmp, "rb") as check:
            if check.read(4) != b"XEX2":
                raise NotHalo3("default.xex is not an Xbox 360 executable")
        title = xex_title_id(tmp)
        if title is not None and title != HALO3_TITLE_ID:
            raise NotHalo3(f"the disc is title {title:08X}, not Halo 3 ({HALO3_TITLE_ID:08X})")
    except NotHalo3 as error:
        if os.path.exists(tmp):
            os.remove(tmp)
        fail(f"{source}: {error}", 2)
    os.replace(tmp, out)
    print(f"default.xex: {os.path.getsize(out)} bytes")


# ---- official APK and Odin from GitHub releases --------------------------------------------------------------------

def is_android_apk(name):
    lower = name.lower()
    return bool(APK_ASSET.fullmatch(lower)) and not any(arch in lower for arch in ("x86", "armeabi", "armv7"))


def pick_apk(listing):
    releases = listing if isinstance(listing, list) else [listing]
    for release in releases:
        if release.get("draft") or release.get("prerelease"):
            continue
        assets = release.get("assets") or []
        if any(is_android_apk(asset.get("name", "")) for asset in assets):
            break
    else:
        fail("no published release has an Android APK")
    best, apk, sums, apk_sum = 0, None, "", ""
    for asset in assets:
        name = asset.get("name", "")
        if name == "SHA256SUMS.txt":
            sums = asset["browser_download_url"]
        elif name == "Halo3-Android-arm64.apk.sha256":
            apk_sum = asset["browser_download_url"]
        elif is_android_apk(name):
            rank = 3 if name == "Halo3-Android-arm64.apk" else 2 if "arm64" in name.lower() else 1
            if rank > best:
                best, apk = rank, asset
    values = {"APK_TAG": release.get("tag_name", ""), "APK_NAME": apk["name"],
              "APK_URL": apk["browser_download_url"], "SUMS_URL": sums, "APK_SUM_URL": apk_sum}
    for key, value in values.items():
        print(f"{key}={shlex.quote(value)}")


def expected_sha256(sums_path, name):
    with open(sums_path, encoding="utf-8", errors="replace") as sums:
        lines = [line.split() for line in sums if line.strip()]
    for fields in lines:
        if len(fields) >= 2 and fields[1].lstrip("*") == name:
            digest = fields[0]
            break
    else:
        digest = lines[0][0] if len(lines) == 1 and len(lines[0]) == 1 else ""
    if not re.fullmatch(r"[0-9a-fA-F]{64}", digest):
        fail(f"no SHA-256 for {name} in {sums_path}")
    print(digest.lower())


def odin_asset(release):
    for asset in release.get("assets") or []:
        if re.fullmatch(r"odin-linux-(arm64|aarch64)-.+\.(tar\.gz|tgz|zip)", asset.get("name", "").lower()):
            print(asset["browser_download_url"])
            return


# ---- APK repackaging ---------------------------------------------------------------------------------------------

def alignment_for(name):
    return LIB_ALIGN if name.startswith("lib/") and name.endswith(".so") else STORED_ALIGN


def alignment_extra(data_start, align):
    """An extra field that moves a stored entry's data from data_start to the next multiple of align."""
    pad = -data_start % align
    if pad == 0:
        return b""
    while pad < 6:  # the field needs its 4-byte header and the 2-byte alignment value
        pad += align
    return struct.pack("<HHH", ALIGN_EXTRA_ID, pad - 4, align) + bytes(pad - 6)


def repack(apk, lib, url, out):
    with open(lib, "rb") as library:
        lib_data = library.read()
    if lib_data[:4] != b"\x7fELF":
        fail(f"{lib} is not an ELF library")
    tmp = out + ".part"
    replaced = set()
    with zipfile.ZipFile(apk) as src, open(tmp, "wb") as raw, zipfile.ZipFile(raw, "w") as dst:
        for info in src.infolist():
            name = info.filename
            if info.is_dir() or SIGNATURE_FILE.fullmatch(name):
                continue
            if name == NATIVE_LIB:
                data = lib_data
                replaced.add(name)
            elif name == UPDATE_URL_ASSET and url:
                data = (url + "\n").encode("utf-8")
                replaced.add(name)
            else:
                data = src.read(name)
            entry = zipfile.ZipInfo(name, date_time=info.date_time)
            entry.external_attr = info.external_attr
            entry.create_system = info.create_system
            if info.compress_type == zipfile.ZIP_STORED or alignment_for(name) == LIB_ALIGN:
                entry.compress_type = zipfile.ZIP_STORED
                entry.extra = alignment_extra(raw.tell() + 30 + len(name.encode("utf-8")), alignment_for(name))
                dst.writestr(entry, data)
            else:
                entry.compress_type = zipfile.ZIP_DEFLATED
                dst.writestr(entry, data, compresslevel=9)
    if NATIVE_LIB not in replaced:
        os.remove(tmp)
        fail(f"{apk} has no {NATIVE_LIB}")
    os.replace(tmp, out)
    print(f"repacked {out} ({os.path.getsize(out)} bytes)")


def check_align(apk):
    problems = []
    with zipfile.ZipFile(apk) as archive, open(apk, "rb") as raw:
        bad = archive.testzip()
        if bad:
            problems.append(f"{bad} fails its CRC check")
        for info in archive.infolist():
            native = alignment_for(info.filename) == LIB_ALIGN
            if info.compress_type != zipfile.ZIP_STORED:
                if native or info.filename == "resources.arsc":
                    problems.append(f"{info.filename} is compressed; Android needs it stored")
                continue
            raw.seek(info.header_offset)
            header = raw.read(30)
            if header[:4] != b"PK\x03\x04":
                problems.append(f"{info.filename}: bad local header")
                continue
            name_length, extra_length = struct.unpack_from("<HH", header, 26)
            start = info.header_offset + 30 + name_length + extra_length
            if start % alignment_for(info.filename):
                problems.append(f"{info.filename}: data at {start} is not {alignment_for(info.filename)}-byte aligned")
    if problems:
        fail("; ".join(problems))
    print(f"{apk}: alignment OK")


def main(argv):
    command, args = (argv[1], argv[2:]) if len(argv) > 1 else ("", [])
    if command == "extract-xex" and len(args) == 2:
        extract_xex(*args)
    elif command == "pick-apk" and not args:
        pick_apk(json.load(sys.stdin))
    elif command == "expected-sha256" and len(args) == 2:
        expected_sha256(*args)
    elif command == "odin-asset" and not args:
        try:
            release = json.load(sys.stdin)
        except ValueError:
            return
        odin_asset(release)
    elif command == "repack" and len(args) == 4:
        repack(*args)
    elif command == "check-align" and len(args) == 1:
        check_align(*args)
    else:
        fail(__doc__.strip(), 2)


if __name__ == "__main__":
    main(sys.argv)
