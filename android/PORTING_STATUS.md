# Android port status

## Verified build milestone

- Qt 5.15.2 Android ARM64 toolchain installs successfully in GitHub Actions.
- The Android Qt Widgets shell compiles with the pinned NDK 21.3.6528147.
- Gradle packaging succeeds with Android platform 31.
- A debug APK was produced and uploaded by workflow run 50849701825 as artifact musescore-android-shell-debug.
- The APK is a build-validation shell only. It has not been device-tested in this workflow.

## What the current APK does not contain

The shell does not yet load, edit, lay out, or play actual MuseScore documents. It contains a temporary staff preview and zoom controls. It is not the completed MuseScore Android port and should not be presented as such.

## Upstream source

The source reference is MuseScore v3.6.2, pinned to commit 3224f342d12f4af8ea782e929c49f5ce85f97da6. The Android core workflow checks out this upstream revision into its build workspace.

## Notation engine integration

An isolated Android CMake target now attempts to compile the upstream global and libmscore libraries for arm64-v8a, separately from the desktop application. The first configure attempt exposed a Qt package-config lookup issue. The workflow now passes the Qt 5.15.2 CMake package directory explicitly; the corrected build is being tested.

## Remaining engineering milestones

1. Compile the upstream notation/model engine for Android ARM64.
2. Link the compiled engine into the Qt Android application.
3. Add real .mscx and .mscz loading and saving.
4. Connect MuseScore layout and engraving to the Android score canvas.
5. Port note entry, editing, selection, playback, and MIDI/audio services.
6. Test installation, file access, rendering, editing, and stability on a physical Android device.

## Important limits

- No claim of full port completion until the upstream engine is integrated and real score workflows pass tests.
- Desktop audio backends (JACK, ALSA, PulseAudio, PortAudio) and desktop packaging are not enabled for Android.
- Preserve GPL notices and audit third-party library, font, and sound-asset licenses before distribution.
