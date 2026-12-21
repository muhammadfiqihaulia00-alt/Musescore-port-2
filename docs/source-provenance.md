# Source provenance

The port is based on the user-supplied MuseScore 3.6.2 source archive.

- File name: `MuseScore-3.6.2.zip`
- ZIP entries: 7,792
- SHA-256: `7dc41f8c60970c0a52d281f5ad1fd5c1e5188cef1b01cc1a47ae3ce980a929ee`
- Root folder: `MuseScore-3.6.2/`
- License file present: `LICENSE.GPL`

The Windows `.msi` installer is not part of the Android source build. The ZIP is retained as the source reference; no claim is made that the full upstream project has already been incorporated into this repository or compiled for Android.

Before distributing a derived APK, preserve the upstream GPL notices and audit the licenses of every bundled third-party library, font, and sound asset.

## Reproducible upstream reference

The matching public upstream source is pinned at tag `v3.6.2`, resolving to commit `3224f342d12f4af8ea782e929c49f5ce85f97da6` in `musescore/MuseScore`. The Android core CI checks out this exact tag into its temporary build workspace; it does not copy the Windows installer into the Android package.

The first Android-specific core target is isolated from the desktop application build and attempts to compile the upstream `global` and `libmscore` targets with the Qt 5.15.2 Android kit. This is an integration experiment until CI confirms a successful ARM64 archive and the app links and exercises it.
