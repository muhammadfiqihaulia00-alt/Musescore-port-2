# Android port status

## Verified engineering milestones

- Qt 5.15.2 Android ARM64 toolchain installs successfully in GitHub Actions.
- The Android Qt Widgets shell has compiled and packaged as a debug APK in earlier workflow runs.
- The upstream MuseScore v3.6.2 notation/model library has now compiled successfully for Android ABI `arm64-v8a`.
- The successful notation-core build produced:
  - `libmscore/liblibmscore.a`
  - `global/libglobal.a`
  - `thirdparty/freetype/libmscore_freetype.a`
- The notation-core artifact was verified as a GitHub Actions artifact from workflow run 50852770218.

## Current integration work

- The Android Qt application project now references the upstream MuseScore include directories and the three native static libraries.
- The Android app source is connected to the upstream `MScore`, `MasterScore`, `MuseScoreCore`, score loading, layout, and page drawing APIs.
- The first integrated link exposed additional application-layer symbols (`NPlayEvent`/`EventMap`, preferences, revision metadata, and the undo logging category). The Android target now includes the upstream MIDI event and preferences translation units and supplies the Android revision/log-category definitions.
- The app resource bundle now includes MuseScore's notation fonts and default resources.
- A combined workflow, `android-full-arm64.yml`, compiles the notation engine, links the Android application, and packages an APK in one reproducible build.
- The combined workflow is currently being tested. A successful core-library build alone does not prove that the complete Android app links or runs.

## Features targeted by the current app bridge

- Load `.mscx` and `.mscz` scores using the MuseScore 3.6.2 file loader.
- Run the real MuseScore layout engine.
- Draw the resulting pages using MuseScore's own engraving output.
- Provide basic page navigation, zoom, and fit-to-screen controls.

These features remain unverified on a physical Android device until the integrated APK is built and tested.

## Remaining engineering milestones

1. Resolve any application compile or native-link errors in the combined Android build.
2. Produce and inspect the integrated ARM64 APK.
3. Install and test on a physical Android device.
4. Implement reliable Android document picking and saving, including Android scoped-storage behavior.
5. Port note entry, selection, editing, undo/redo, playback, and MIDI/audio services.
6. Test real score files, large scores, fonts, layout, and stability.

## Important limits

- The current work is not yet a completed MuseScore Android port.
- The successful notation-core artifact is a set of native static libraries, not an installable application.
- Desktop audio backends (JACK, ALSA, PulseAudio, PortAudio) and desktop packaging are not enabled for Android.
- Preserve GPL notices and audit third-party library, font, and sound-asset licenses before distribution.
