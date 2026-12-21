# Android port status

## Implemented in this branch

- A Qt 5.15.2 Android qmake project targeting `arm64-v8a`.
- A minimal Qt Widgets application shell with a scrollable score-preview canvas and zoom controls.
- An Android manifest for the Qt activity.
- A GitHub Actions workflow that installs the Android toolchain, builds the shell, packages a debug APK, and uploads it as a workflow artifact.

This shell is a packaging and device-integration milestone only. It does not yet load or edit real MuseScore files and does not include the MuseScore notation engine.

The first CI attempt stopped during Android SDK setup because the runner used JDK 11 while the current SDK command-line tools require JDK 17. The workflow has been updated to use JDK 17 for SDK installation, then switch to JDK 11 for the Qt 5.15.2 build tools. The corrected workflow still needs a fresh successful run.

## Source-tree findings from the supplied MuseScore 3.6.2 ZIP

- Root `CMakeLists.txt` requires Qt through a custom `FindQt5.cmake` and sets a minimum Qt version of 5.8.
- The default build enables several desktop-oriented features and audio backends: Qt WebEngine, JACK, PulseAudio, ALSA, PortAudio, and PortMidi.
- The root build contains Unix packaging and library assumptions, including Linux desktop packaging and linking `rt`.
- `mscore/CMakeLists.txt` builds a large desktop Qt Widgets application and an inspector plugin as a shared library.
- The source contains a small number of `Q_OS_ANDROID` conditional sections, but no complete Android application target or Android build workflow.
- The uploaded archive contains the source tree but not a ready-made Android Qt kit or the Android SDK/NDK.

## Why the full application is not built by this workflow yet

The upstream desktop CMake graph needs a dedicated Android platform path. The first integration work must separate reusable notation/model/rendering code from desktop-only windows, plugins, packaging, and audio drivers. The Qt shell is deliberately isolated so the Android toolchain can be validated before changing the upstream build graph.

## Next engineering milestones

1. Confirm the shell APK builds in GitHub Actions and installs on an ARM64 Android device.
2. Add a source-sync step for the exact MuseScore 3.6.2 revision, including submodule handling.
3. Create an Android-specific CMake target for reusable notation/model code.
4. Add score-file access and render a real `.mscz`/`.mscx` score.
5. Port editing interactions and audio/MIDI services in separate stages.
