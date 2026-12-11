#!/usr/bin/env bash
# Termux bootstrap for build-on-phone.sh. Paste this into Termux, for the first run and every run after:
#
#   curl -fsSL https://raw.githubusercontent.com/Russianranger/halo-3-b/master/port/packaging/android/ondevice/get.sh | bash
#
# It installs git, fetches the newest version of this repository into ~/halo3-build/src, and starts the build.
set -euo pipefail
repo=${HALO3_REPO_URL:-https://github.com/Russianranger/halo-3-b}
branch=${HALO3_BRANCH:-master}
src=$HOME/halo3-build/src

command -v git >/dev/null || pkg install -y -o Dpkg::Options::=--force-confnew git
if [ -d "$src/.git" ]; then
  git -C "$src" fetch --depth 1 origin "$branch"
  git -C "$src" reset --hard FETCH_HEAD
else
  mkdir -p "${src%/*}"
  git clone --depth 1 --branch "$branch" "$repo" "$src"
fi
exec bash "$src/port/packaging/android/ondevice/build-on-phone.sh" "$@" < /dev/null
