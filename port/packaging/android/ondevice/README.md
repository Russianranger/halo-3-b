# Building the Android APK on the phone

For players without a computer. The build runs on an ARM64 Android phone in [Termux](https://termux.dev), inside a
Debian container that `proot-distro` sets up, and produces an APK of this repository's code.

## What you need

- Termux, installed from F-Droid or from its GitHub releases page.
- Your Halo 3 game disc as an ISO in your phone's storage (Download is fine). The ODST multiplayer disc won't work.
- About 15 GB free, Wi-Fi (the first run downloads about 3 GB), and the phone plugged in. The build takes a few
  hours.

## Run it

Paste this into Termux:

```sh
curl -fsSL https://raw.githubusercontent.com/Russianranger/halo-3-b/master/port/packaging/android/ondevice/get.sh | bash
```

Run the same command again after any failure: it skips finished steps and resumes the build. If more than one ISO is
in your storage and the wrong one is picked, start it with `HALO3_ISO=/storage/emulated/0/Download/your.iso` in front
of `bash`. `JOBS=2` in the same place lowers the number of parallel compiles if the phone runs out of memory.

## What it does

1. `get.sh` installs git and fetches the newest version of this repository into `~/halo3-build/src`.
2. `build-on-phone.sh` copies `default.xex` out of your ISO, installs Debian with `proot-distro`, and runs
   `debian-build.sh` inside it.
3. `debian-build.sh` installs the build tools (Debian packages, LLVM 22 from apt.llvm.org, the Android NDK r28c
   headers and libraries, and Odin), converts `default.xex` to `default.pe`, and builds `libhalo3.so`. It then puts
   that library into the official APK of the upstream release this code matches (`APK_RELEASE` in
   `debian-build.sh`, now v0.11.3, or v0.11.2's if that release lists no APK) and signs the result with a key of
   your own.
4. The APK is saved as `Download/Halo3-botfix-arm64.apk`. `default.pe` and the signing key are saved in
   `Download/halo3-build`.

The NDK only publishes x86_64 compilers, so the build uses its headers and libraries with Debian's ARM64 LLVM, set to
link with compiler-rt, libunwind and lld the way the NDK's own clang does. The Java part, resources and bundled data
of the official APK are reused as they are, since they match this code.

## Installing the result

The APK is signed with your key, so Android won't install it over the official app. Uninstall the official app first.
That deletes the app's saves, profiles and imported disc. Then install the new APK and import your ISO again. Keep
`Download/halo3-build/signing-key`: rebuilds signed with it install as normal updates.

If a build fails, its log is saved as `Download/halo3-build/last-build-log.txt`.
