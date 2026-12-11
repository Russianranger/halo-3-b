#!/usr/bin/env bash
# Build the Halo 3 Android port on an ARM64 Android phone, with no computer. Run it in Termux (the F-Droid or GitHub
# build), normally through get.sh, which updates this checkout first.
#
#   1. takes default.xex from your Halo 3 ISO (found in your storage, or HALO3_ISO=/path/to/disc.iso);
#   2. sets up a Debian container with proot-distro and runs debian-build.sh in it, which installs the tools,
#      builds libhalo3.so from this checkout (bot fix included) and puts it into the official APK, signed with a key
#      of your own;
#   3. saves Halo3-botfix-arm64.apk to Download, with default.pe and the signing key in Download/halo3-build.
#
# Running it again skips finished steps and resumes the build. JOBS=N sets the number of parallel compiles.
set -euo pipefail

W=$HOME/halo3-build
here=$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)
SRC=$(cd "$here/../../../.." && pwd)
SHARED=/storage/emulated/0
EXPORT=$SHARED/Download/halo3-build
APK_NAME=Halo3-botfix-arm64.apk
tools_py=$here/ondevice_tools.py

step() { printf '\n==> %s\n' "$*"; }
die() { printf '\nERROR: %s\n' "$*" >&2; exit 1; }

case ${PREFIX:-} in */com.termux/*) ;; *) die "run this in the Termux app on your phone" ;; esac
[ "$(uname -m)" = aarch64 ] || die "this needs a 64-bit ARM phone (this one reports $(uname -m))"
case $SRC/ in "$HOME"/*) ;; *) die "the checkout must be inside the Termux home folder, not $SRC" ;; esac

mkdir -p "$W/logs"
log=$W/logs/build-$(date +%Y%m%d-%H%M%S).log
exec > >(tee -a "$log") 2>&1
finish() {
  local status=$?
  termux-wake-unlock >/dev/null 2>&1 || true
  if [ "$status" -ne 0 ]; then
    if mkdir -p "$EXPORT" 2>/dev/null && cp -f "$log" "$EXPORT/last-build-log.txt" 2>/dev/null; then
      printf '\nThe build stopped. Its log is saved as Download/halo3-build/last-build-log.txt.\n'
    fi
    printf 'Run the same command again to resume.\n'
  fi
}
trap finish EXIT

cat <<'EOF'
Halo 3 Android build, on this phone
 - Keep Termux open and the phone plugged in. The first run downloads about 3 GB and builds for a few hours.
 - If Android stops the build ("Process completed (signal 9)"), run the same command again: it picks up where it
   stopped. On Android 14 or newer, turning on "Disable child process restrictions" in Developer options helps.
EOF
termux-wake-lock >/dev/null 2>&1 || true

step "Storage access"
if ! ls "$SHARED/Download" >/dev/null 2>&1; then
  echo "Allow Termux to access your files in the dialog that opens."
  termux-setup-storage || true
  for _ in $(seq 1 90); do
    if ls "$SHARED/Download" >/dev/null 2>&1; then break; fi
    sleep 2
  done
fi
ls "$SHARED/Download" >/dev/null 2>&1 || die "Termux can't read your storage; run termux-setup-storage and allow access"
free_gb=$(( $(df -Pk "$HOME" | awk 'NR == 2 { print $4 }') / 1048576 ))
echo "Free space: ${free_gb} GB"
if [ "$free_gb" -lt 15 ]; then echo "warning: the build needs about 15 GB free"; fi

step "Termux packages"
need=()
command -v proot-distro >/dev/null || need+=(proot-distro)
command -v python3 >/dev/null || need+=(python)
if [ ${#need[@]} -gt 0 ]; then
  pkg install -y -o Dpkg::Options::=--force-confnew "${need[@]}"
fi

step "Halo 3 disc"
if [ ! -s "$W/default.xex" ]; then
  candidates=()
  if [ -n "${HALO3_ISO:-}" ]; then
    candidates=("$HALO3_ISO")
  else
    # Large .iso files anywhere in your storage except Android/, names mentioning Halo first.
    while IFS= read -r file; do candidates+=("$file"); done < <(
      find "$SHARED" -maxdepth 4 -path "$SHARED/Android" -prune -o -type f -iname '*.iso' -size +1000M -print 2>/dev/null |
        awk '{ print (tolower($0) ~ /halo/ ? 0 : 1) "\t" $0 }' | sort | cut -f2-)
  fi
  [ ${#candidates[@]} -gt 0 ] || die "no disc image found; put your Halo 3 ISO in Download, or run with HALO3_ISO=/path/to/it"
  for iso in "${candidates[@]}"; do
    echo "Checking $iso"
    if python3 "$tools_py" extract-xex "$iso" "$W/default.xex"; then
      echo "Took default.xex from $iso"
      break
    fi
  done
  [ -s "$W/default.xex" ] || die "none of those is the Halo 3 game disc"
else
  echo "Already have default.xex"
fi

# Fallback if GitHub can't be reached later: an official APK you downloaded yourself.
local_apk=$(ls -t "$SHARED"/Download/Halo3-Android-arm64*.apk 2>/dev/null | head -n 1 || true)
if [ -n "$local_apk" ]; then cp -f "$local_apk" "$W/official-local.apk"; fi
# Keep signing with the same key after a Termux reinstall, so rebuilds install as updates.
if [ ! -s "$W/keys/halo3-local.p12" ] && [ -s "$EXPORT/signing-key/halo3-local.p12" ]; then
  mkdir -p "$W/keys"
  cp -f "$EXPORT/signing-key/halo3-local.p12" "$EXPORT/signing-key/password.txt" "$W/keys/"
fi

step "Debian container"
if ! proot-distro login debian -- true >/dev/null 2>&1; then
  proot-distro install debian
fi

step "Building inside Debian"
# --termux-home mounts this Termux home folder at /root in the container.
proot-distro login --termux-home debian -- env HALO3_WORK=/root/halo3-build JOBS="${JOBS:-}" \
  HALO3_UPDATE_URL="${HALO3_UPDATE_URL:-}" bash "/root/${SRC#"$HOME"/}/port/packaging/android/ondevice/debian-build.sh"

step "Saving to Download"
[ -s "$W/out/$APK_NAME" ] || die "Debian finished without $APK_NAME"
mkdir -p "$EXPORT/signing-key"
cp -f "$W/out/$APK_NAME" "$SHARED/Download/$APK_NAME"
cp -f "$W/default.pe" "$EXPORT/default.pe"
cp -f "$W/keys/halo3-local.p12" "$W/keys/password.txt" "$EXPORT/signing-key/"
rm -f "$EXPORT/last-build-log.txt"
cat <<EOF

Done: Download/$APK_NAME

Before you install it:
 1. It's signed with your own key, so Android won't install it over the official app. Uninstall the official
    Halo 3 app first. That deletes the app's saves, profiles and imported disc.
 2. Open Download/$APK_NAME to install it, then import your Halo 3 ISO in the app again.

Keep Download/halo3-build/signing-key. Rebuilds signed with it install as normal updates.
EOF
