#!/usr/bin/env bash
# Stage 2 of build-on-phone.sh. Runs inside the proot Debian container, with the Termux home mounted at /root.
#
# Installs the toolchain (Debian packages, LLVM 22 from apt.llvm.org, the Android NDK's headers and libraries, Odin),
# converts default.xex to default.pe, builds libhalo3.so from this checkout, puts it into the matching official APK,
# and signs that with a key kept in the work folder. Finished steps are skipped when the tool runs again, and the
# build resumes where it stopped.
set -euo pipefail

W=${HALO3_WORK:-/root/halo3-build}
here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
SRC=$(cd "$here/../../../.." && pwd)
BUILD=$W/build
DL=$W/downloads
TOOLS=$W/tools
OUT=$W/out
KEYS=$W/keys
tools_py=$here/ondevice_tools.py

LLVM_MAJOR=22
LLVM=/usr/lib/llvm-$LLVM_MAJOR
# The apt.llvm.org key check from port/build/container/Containerfile.
LLVM_GPG_SHA256=8b2a587ffd672c4687e7581dad4b2f6c1bb2ad6b480cd9771ba2ff48e0b8c75d
# 28.2.13676358, the NDK port/build/toolchains/aarch64-linux-android.cmake expects.
NDK_VERSION=r28c
NDK_SHA1=a7b54a5de87fecd125a17d54f73c446199e72a64
ODIN_TAG=dev-2026-11a
UPSTREAM=${HALO3_UPSTREAM:-summers-aaron/halo-3}
# The official release whose Android app (Java code, resources, shader data) matches this checkout. The rebuilt
# library goes into that release's APK, so change this together with the source (upstream's public source is at
# v0.11.3; its later tags point at the same commit).
APK_RELEASE=${HALO3_APK_RELEASE:-v0.11.3}
# The release before it, used only when that release turns out to list no Android APK (an older app around the new
# library: it runs, with the older release's bundled shader data). None when HALO3_APK_RELEASE chose the release.
APK_FALLBACK=v0.11.2
[ -z "${HALO3_APK_RELEASE:-}" ] || APK_FALLBACK=
UPDATE_URL=${HALO3_UPDATE_URL:-https://api.github.com/repos/Russianranger/halo-3-b/releases?per_page=20}
APK_OUT=$OUT/Halo3-botfix-arm64.apk

step() { printf '\n==> %s\n' "$*"; }
die() { printf '\nERROR: %s\n' "$*" >&2; exit 1; }
fetch() {  # fetch URL DEST: resumable download
  [ -s "$2" ] && return 0
  curl -fL --retry 5 --retry-delay 10 --connect-timeout 30 -C - -o "$2.part" "$1"
  mv -f "$2.part" "$2"
}
github() {
  curl -fsSL --retry 3 -H 'Accept: application/vnd.github+json' -H 'User-Agent: halo3-ondevice-build' \
    "https://api.github.com/$1"
}
apt_install() { apt-get install -y --no-install-recommends "$@"; }

mkdir -p "$DL" "$TOOLS" "$OUT" "$KEYS"
export DEBIAN_FRONTEND=noninteractive LC_ALL=C.UTF-8
[ "$(uname -m)" = aarch64 ] || die "expected an ARM64 container, got $(uname -m)"
[ -f "$SRC/port/build/CMakeLists.txt" ] || die "no Halo 3 checkout at $SRC"

step "Debian packages"
packages=(ca-certificates curl gnupg git cmake ninja-build python3 python3-pil python3-fonttools inkscape librsvg2-bin
  file gawk zip unzip xz-utils build-essential default-jdk-headless apksigner)
missing=()
for package in "${packages[@]}"; do
  dpkg-query -W -f='${Status}' "$package" 2>/dev/null | grep -q 'install ok installed' || missing+=("$package")
done
if [ ${#missing[@]} -gt 0 ]; then
  apt-get update
  apt_install "${missing[@]}"
fi

step "LLVM $LLVM_MAJOR"
if [ ! -x "$LLVM/bin/clang" ] || [ ! -x "$LLVM/bin/ld.lld" ] || [ ! -x "$LLVM/bin/llvm-objcopy" ]; then
  codename=$(. /etc/os-release && echo "$VERSION_CODENAME")
  curl -fsSL -o /tmp/llvm.gpg.key https://apt.llvm.org/llvm-snapshot.gpg.key
  echo "$LLVM_GPG_SHA256  /tmp/llvm.gpg.key" | sha256sum -c - >/dev/null ||
    die "the apt.llvm.org signing key doesn't match the one the project pins"
  gpg --batch --yes --dearmor -o /usr/share/keyrings/llvm.gpg /tmp/llvm.gpg.key
  echo "deb [signed-by=/usr/share/keyrings/llvm.gpg] https://apt.llvm.org/$codename/ llvm-toolchain-$codename-$LLVM_MAJOR main" \
    > "/etc/apt/sources.list.d/llvm$LLVM_MAJOR.list"
  apt-get update
  apt_install "clang-$LLVM_MAJOR" "lld-$LLVM_MAJOR" "llvm-$LLVM_MAJOR"
fi
for tool in clang clang++ ld.lld lld llvm-ar llvm-nm llvm-objcopy llvm-objdump llvm-ranlib llvm-readelf llvm-readobj llvm-strip; do
  if [ -e "$LLVM/bin/$tool" ]; then ln -sf "$LLVM/bin/$tool" "/usr/local/bin/$tool"; fi
done
"$LLVM/bin/clang" --version | head -n 1

step "Android NDK $NDK_VERSION headers and libraries"
NDK=$TOOLS/android-ndk-$NDK_VERSION
TC=$NDK/toolchains/llvm/prebuilt/linux-x86_64
SYSROOT=$TC/sysroot
if [ ! -f "$NDK/.halo3-ready" ]; then
  zip=$DL/android-ndk-$NDK_VERSION-linux.zip
  fetch "https://dl.google.com/android/repository/android-ndk-$NDK_VERSION-linux.zip" "$zip"
  if ! echo "$NDK_SHA1  $zip" | sha1sum -c - >/dev/null; then
    rm -f "$zip"
    die "the NDK download was corrupt and has been deleted; run the tool again"
  fi
  rm -rf "$NDK"
  p=android-ndk-$NDK_VERSION
  t=$p/toolchains/llvm/prebuilt/linux-x86_64
  # The NDK's compilers are x86_64 programs; only its target headers, libraries and CMake files are needed here.
  status=0
  unzip -q -o "$zip" "$p/source.properties" "$p/build/*" "$p/meta/*" "$p/sources/android/native_app_glue/*" \
    "$t/sysroot/*" "$t/lib/clang/*" "$t/lib64/clang/*" "$t/AndroidVersion.txt" -d "$TOOLS" || status=$?
  [ "$status" -eq 0 ] || [ "$status" -eq 11 ] || die "unzip failed with status $status"
  for need in "$NDK/build/cmake/android.toolchain.cmake" "$SYSROOT/usr/include/stdio.h" \
      "$NDK/sources/android/native_app_glue/android_native_app_glue.c"; do
    [ -e "$need" ] || die "the NDK is missing $need"
  done
  touch "$NDK/.halo3-ready"
  rm -f "$zip"
fi
# Fill the NDK's host-compiler slot (the NDK's CMake files look there on any Linux host) with ARM64 LLVM, rewritten
# on every run. Links get the defaults the NDK's own clang has built in: lld, compiler-rt and libunwind. Debian's
# clang would otherwise link libgcc, which Android doesn't have.
mkdir -p "$TC/bin"
for driver in clang clang++; do
  cat > "$TC/bin/$driver" <<EOF
#!/bin/sh
for arg in "\$@"; do
  case "\$arg" in -c|-S|-E|-M|-MM) exec "$LLVM/bin/$driver" "\$@" ;; esac
done
exec "$LLVM/bin/$driver" -fuse-ld=lld -rtlib=compiler-rt --unwindlib=libunwind "\$@"
EOF
  chmod 755 "$TC/bin/$driver"
done
for tool in ld.lld lld llvm-ar llvm-nm llvm-objcopy llvm-objdump llvm-ranlib llvm-readelf llvm-readobj llvm-strip \
    llvm-size llvm-symbolizer; do
  if [ -e "$LLVM/bin/$tool" ]; then ln -sf "$LLVM/bin/$tool" "$TC/bin/$tool"; fi
done
# Android's compiler-rt and libunwind come from the NDK; LLVM's own packages only carry the Linux ones.
resource=$("$LLVM/bin/clang" -print-resource-dir)
if [ ! -f "$resource/lib/linux/libclang_rt.builtins-aarch64-android.a" ]; then
  builtins=$(find "$TC" -name 'libclang_rt.builtins-aarch64-android.a' -print -quit)
  [ -n "$builtins" ] || die "the NDK has no Android compiler-rt for aarch64"
  runtime=$(dirname "$builtins")
  mkdir -p "$resource/lib/linux"
  cp -a "$runtime"/*aarch64-android* "$resource/lib/linux/"
  if [ -d "$runtime/aarch64" ]; then cp -a "$runtime/aarch64" "$resource/lib/linux/"; fi
fi
probe=$W/probe
mkdir -p "$probe"
printf '#include <string>\nextern "C" int halo3_probe(const char *s) { return (int)std::string(s).size(); }\n' \
  > "$probe/probe.cpp"
"$TC/bin/clang++" --target=aarch64-none-linux-android28 --sysroot="$SYSROOT" -fPIC -shared -static-libstdc++ \
  "$probe/probe.cpp" -o "$probe/libprobe.so" || die "the Android toolchain can't link a test library"
echo "Android toolchain OK"

step "Odin $ODIN_TAG"
ODIN_DIR=$TOOLS/odin-$ODIN_TAG
if [ ! -x "$ODIN_DIR/odin" ]; then
  rm -rf "$ODIN_DIR" "$ODIN_DIR.tmp"
  url=$(github "repos/odin-lang/Odin/releases/tags/$ODIN_TAG" | python3 "$tools_py" odin-asset || true)
  if [ -n "$url" ]; then
    archive=$DL/${url##*/}
    fetch "$url" "$archive"
    mkdir -p "$ODIN_DIR.tmp"
    case $archive in
      *.zip) unzip -q "$archive" -d "$ODIN_DIR.tmp" ;;
      *) tar -xzf "$archive" -C "$ODIN_DIR.tmp" ;;
    esac
    found=$(find "$ODIN_DIR.tmp" -type f -name odin -print -quit)
    [ -n "$found" ] || die "the Odin archive has no odin program"
    mv "$(dirname "$found")" "$ODIN_DIR"
    rm -rf "$ODIN_DIR.tmp"
  else
    echo "No ARM64 Linux build of Odin $ODIN_TAG is published; building it from source."
    apt_install llvm-19-dev zlib1g-dev libzstd-dev libxml2-dev
    git clone --depth 1 --branch "$ODIN_TAG" https://github.com/odin-lang/Odin "$ODIN_DIR"
    built=0
    for version in 19 "$LLVM_MAJOR"; do
      if [ "$version" != 19 ]; then apt_install "llvm-$version-dev"; fi
      if (cd "$ODIN_DIR" && LLVM_CONFIG="llvm-config-$version" CXX="$LLVM/bin/clang++" ./build_odin.sh release); then
        built=1
        break
      fi
    done
    [ "$built" = 1 ] || die "Odin $ODIN_TAG didn't build with LLVM 19 or $LLVM_MAJOR"
  fi
fi
export ODIN_ROOT=$ODIN_DIR
export PATH=$ODIN_DIR:$PATH
odin version

step "default.pe from your disc"
[ -s "$W/default.xex" ] || die "$W/default.xex is missing (the Termux step takes it from your ISO)"
if [ ! -s "$W/default.pe" ] || [ "$W/default.xex" -nt "$W/default.pe" ]; then
  odin build "$SRC/port/tools/xex2pe" -out:"$TOOLS/xex2pe" -o:speed
  "$TOOLS/xex2pe" "$W/default.xex" "$W/default.pe.part"
  mv -f "$W/default.pe.part" "$W/default.pe"
fi
ls -l "$W/default.pe"

step "Building libhalo3.so (the long part: expect a few hours)"
# The commit built (the app's version stays the official release's: only the game library changes). The game shows
# it too: the Service Record's sign-in toast and Guide page.
echo "Source: $(git -c safe.directory='*' -C "$SRC" log -1 --format='%h %s (%cd)' --date=short 2>/dev/null ||
  echo 'unknown commit')"
mem_kb=$(awk '/^MemTotal:/ { print $2 }' /proc/meminfo)
cpus=$(nproc)
jobs=$(( mem_kb / (2500 * 1024) ))  # about 2.5 GB of RAM per compiler
if [ "$jobs" -lt 1 ]; then jobs=1; fi
if [ "$jobs" -gt "$cpus" ]; then jobs=$cpus; fi
JOBS=${JOBS:-$jobs}
export JOBS
echo "Using $JOBS parallel jobs ($cpus cores, $(( mem_kb / 1024 )) MB RAM). Set JOBS=N to change this."
# The toolchain file also runs inside CMake's compiler-test projects, which see the environment but not -D values.
# Ninja reruns CMake when build files change, so this stays exported for the build too.
export ANDROID_NDK_HOME=$NDK
if [ ! -f "$BUILD/build.ninja" ]; then
  # Nothing has been built without build.ninja; drop what a failed configure left so it can't carry over.
  rm -rf "$BUILD/CMakeCache.txt" "$BUILD/CMakeFiles"
  cmake -S "$SRC/port/build" -B "$BUILD" -G Ninja \
    --toolchain "$SRC/port/build/toolchains/aarch64-linux-android.cmake" \
    -DANDROID_NDK="$NDK" -DANDROID_USE_LEGACY_TOOLCHAIN_FILE=ON \
    -DHALO3_ANDROID_GAME_CLANG="$LLVM/bin/clang" \
    -DHALO3_RETAIL_PE="$W/default.pe" \
    -DCMAKE_BUILD_TYPE=RelWithDebInfo \
    -DCMAKE_C_FLAGS_RELWITHDEBINFO="-O2 -DNDEBUG" -DCMAKE_CXX_FLAGS_RELWITHDEBINFO="-O2 -DNDEBUG" \
    -DHALO3_RELEASE_BUILD=ON
fi
ninja -C "$BUILD" -j "$JOBS" halo3
[ -s "$BUILD/libhalo3.so" ] || die "the build finished without libhalo3.so"

# official_apk TAG: release TAG's Android APK, downloaded once and checked, at $official. Returns 1 when GitHub can't be
# reached (try again later), 2 when the release lists no Android APK. (Called in a test, so set -e is off inside: each
# step that can fail returns by hand.)
official_apk() {
  local tag=$1 listing picks download sums expected actual
  official=$DL/official-${tag//[^A-Za-z0-9._-]/_}.apk
  [ -s "$official" ] && return 0
  listing=$(github "repos/$UPSTREAM/releases/tags/$tag") || return 1
  picks=$(printf '%s' "$listing" | python3 "$tools_py" pick-apk) || return 2
  eval "$picks"
  echo "Using $APK_NAME from release $APK_TAG of $UPSTREAM"
  download=$DL/${APK_TAG//[^A-Za-z0-9._-]/_}-$APK_NAME
  fetch "$APK_URL" "$download" || return 1
  sums=$download.sums
  rm -f "$sums"
  if [ -n "$SUMS_URL" ]; then curl -fsSL -o "$sums" "$SUMS_URL" || true
  elif [ -n "$APK_SUM_URL" ]; then curl -fsSL -o "$sums" "$APK_SUM_URL" || true
  fi
  if [ -s "$sums" ]; then
    expected=$(python3 "$tools_py" expected-sha256 "$sums" "$APK_NAME") || expected=missing
    actual=$(sha256sum "$download" | cut -d' ' -f1)
    if [ "$expected" != "$actual" ]; then
      rm -f "$download"
      die "the official APK failed its checksum and was deleted; run the tool again"
    fi
    echo "Checksum OK"
  else
    echo "warning: the release has no checksum for the APK"
  fi
  cp -f "$download" "$official" || return 1
}

step "Official $APK_RELEASE APK to rebuild"
status=0
official_apk "$APK_RELEASE" || status=$?
if [ "$status" -eq 2 ] && [ -n "$APK_FALLBACK" ]; then
  # Only a release without an APK falls back: a network failure stops instead, since a build from the older app
  # would not install over one from the newer (a lower version code).
  echo "warning: release $APK_RELEASE lists no Android APK; using release $APK_FALLBACK's app"
  status=0
  official_apk "$APK_FALLBACK" || status=$?
fi
[ "$status" -eq 0 ] ||
  die "couldn't download the official $APK_RELEASE APK from github.com/$UPSTREAM; run the tool again"

step "Packaging and signing"
stage=$W/stage
rm -rf "$stage"
mkdir -p "$stage"
"$LLVM/bin/llvm-strip" --strip-unneeded -o "$stage/libhalo3.so" "$BUILD/libhalo3.so"
python3 "$tools_py" repack "$official" "$stage/libhalo3.so" "$UPDATE_URL" "$stage/unsigned.apk"
python3 "$tools_py" check-align "$stage/unsigned.apk"
keystore=$KEYS/halo3-local.p12
password=$KEYS/password.txt
if [ ! -s "$keystore" ]; then
  echo "Creating your signing key"
  python3 -c 'import secrets; print(secrets.token_hex(24))' > "$password"
  keytool -genkeypair -noprompt -storetype PKCS12 -keystore "$keystore" -alias halo3 -keyalg RSA -keysize 4096 \
    -validity 10000 -dname "CN=Halo 3 local build" -storepass:file "$password" -keypass:file "$password"
fi
v4=()
if apksigner sign --help 2>&1 | grep -q -- '--v4-signing-enabled'; then v4=(--v4-signing-enabled false); fi
# apksigner reads successive lines when two passwords name the same file, so both come from the environment.
HALO3_KEYSTORE_PASS=$(head -n 1 "$password") apksigner sign --ks "$keystore" --ks-key-alias halo3 \
  --ks-pass env:HALO3_KEYSTORE_PASS --key-pass env:HALO3_KEYSTORE_PASS \
  "${v4[@]}" --out "$stage/signed.apk" "$stage/unsigned.apk"
apksigner verify --verbose "$stage/signed.apk"
python3 "$tools_py" check-align "$stage/signed.apk"
mv -f "$stage/signed.apk" "$APK_OUT"
rm -rf "$stage"
step "Built $APK_OUT"
