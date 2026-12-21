# Android build blockers and next implementation steps

This document records verified blockers from the supplied MuseScore 3.6.2 archive.

## Missing Android project infrastructure
The archive contains no Android application directory, AndroidManifest.xml, Gradle wrapper/build files, or Android deployment configuration. The only `.pro` file discovered is for the separate `bww2mxml` command-line utility.

## Desktop assumptions in the build
- The root CMake file requires `qmake` and invokes the repository's custom Qt 5 finder.
- Qt's configured module list includes desktop UI and tools such as Widgets, PrintSupport, OpenGL, Help, LinguistTools, and WebEngine (enabled by the default build option).
- The default configuration enables desktop audio integrations including JACK, PulseAudio, ALSA, PortAudio, and PortMidi.
- The existing top-level build configures desktop-specific source and dependency discovery. An Android toolchain alone will not make this target Android-compatible.

## Immediate implementation sequence
1. Create a separate Android app target and build pipeline; do not alter the desktop target as the first step.
2. Pin a Qt 5 Android kit compatible with the codebase and a matching Android SDK/NDK/CMake combination.
3. Start with a minimal Qt Android app that builds and launches on ARM64.
4. Add a native bridge around the reusable MuseScore score model and layout/rendering code.
5. Port file access and touch editing.
6. Integrate audio and MIDI only after score display is stable.

## Do not do yet
- Do not turn on WebEngine, printing, desktop audio backends, JACK, ALSA, or PulseAudio for Android without a specific supported implementation.
- Do not add an arbitrary Gradle/NDK version and call it a working build.
- Do not claim an APK exists until a CI build succeeds and a device launch test is recorded.

## Device target
Use Android ARM64 (`arm64-v8a`) as the first target unless a later device/build constraint requires otherwise.
