# Android build blockers and next implementation steps

This document records verified blockers from the supplied MuseScore 3.6.2 archive.

## Missing upstream Android infrastructure
The archive contains no complete Android application target, Android manifest, or Android deployment workflow. The upstream build is centered on the desktop application.

## Desktop assumptions in the build
- The root CMake file requires `qmake` and invokes the repository's custom Qt 5 finder.
- Qt's configured module list includes desktop UI and tools such as Widgets, PrintSupport, OpenGL, Help, LinguistTools, and WebEngine (enabled by the default build option).
- The default configuration enables desktop audio integrations including JACK, PulseAudio, ALSA, PortAudio, and PortMidi.
- The existing top-level build configures desktop-specific source and dependency discovery. An Android toolchain alone will not make this target Android-compatible.
- The main desktop UI target contains a large amount of desktop-specific UI and a shared inspector plugin target.

## Work already added in this repository
A separate Qt 5.15.2 qmake shell project targets Android ARM64, with a basic Qt Widgets score-preview screen and a GitHub Actions workflow to package a debug APK. It is deliberately separate from the upstream source so the toolchain can be validated without pretending that the full MuseScore desktop target is already Android-compatible.

## Immediate implementation sequence
1. Get the shell workflow to produce an APK and test launch on an ARM64 Android device.
2. Bring the exact MuseScore 3.6.2 source into the CI build workspace, including required submodules.
3. Create an Android-specific CMake target for reusable notation/model code.
4. Add score-file access and render a real `.mscz`/`.mscx` score.
5. Port editing interactions and audio/MIDI services in separate stages.

## Do not do yet
- Do not enable WebEngine, printing, desktop audio backends, JACK, ALSA, or PulseAudio for Android without a supported implementation.
- Do not add arbitrary Gradle/NDK versions and call them a working build.
- Do not claim an APK exists until CI succeeds and a device launch test is recorded.

## First device target
Android ARM64 (`arm64-v8a`).
