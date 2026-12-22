# MuseScore 3.6.2 Android port architecture notes

This note is based on direct inspection of the uploaded `MuseScore-3.6.2.zip` archive (7,792 ZIP entries). It describes a staged port, not a claim that the full desktop program already builds on Android.

## What is reusable

### `global/`
The `global/CMakeLists.txt` creates a static `global` library and requests Qt 5 Core. It recursively collects the directory's C++ sources and headers. This is a plausible early native-library target, subject to a compile audit for platform-specific APIs and missing upstream dependencies.

### `libmscore/`
The `libmscore/CMakeLists.txt` creates a static `libmscore` library. Its source list includes score/model, note, staff, measure, layout, XML reader/writer, score-file, undo, and related notation logic. It includes headers from `thirdparty/dtl` and `global/`, and declares dependencies on the generated `all.h` precompiled-header setup plus `mops1` and `mops2` on non-MSVC builds.

This makes `libmscore` the strongest first candidate for extracting real score functionality. It is not a drop-in standalone library: its complete transitive dependencies and platform assumptions must be resolved before creating an Android target.

## What is desktop-specific

### `mscore/`
The main application CMake file configures the large Qt Widgets desktop application, widgets, resources, application services, and an inspector shared-library plugin. This target should not be compiled as the first Android milestone. The Android app needs a new platform shell that calls reusable notation APIs rather than attempting to launch the desktop main window.

### Root build configuration
The root CMake configuration:
- Requires `qmake` and uses a custom Qt 5 finder.
- Requests many optional Qt modules, including Widgets, PrintSupport, OpenGL, Help, LinguistTools, QML/Quick modules, and WebEngine modules when enabled.
- Enables desktop audio integrations by default, including JACK, PulseAudio, ALSA, PortAudio, and PortMidi.
- Configures platform-specific dependencies and packaging paths.

These defaults are not suitable as-is for Android. The first native integration should avoid the root desktop target and only add dependencies proven necessary by the selected library target.

## Recommended integration sequence

1. Keep the current Qt Android shell as a separate packaging/device test.
2. Add a source-sync step that checks out the exact MuseScore 3.6.2 source revision into the CI workspace. Preserve the uploaded ZIP as the version reference and record its checksum/revision in the project.
3. Build a dependency inventory for `global` and `libmscore`, including generated headers, third-party folders, Qt modules, and compiler flags.
4. Create a dedicated Android CMake subproject for `global` and `libmscore`; do not include `mscore/` desktop UI or inspector plugin initially.
5. Add a small JNI/Qt bridge or a Qt C++ API that can open a known `.mscx` fixture and report score structure.
6. Render a real score using MuseScore's layout/painting code in a touch-friendly Android view.
7. Add `.mscz` archive loading, editing commands, audio output, and MIDI in separate milestones.

## Acceptance criteria

- The shell APK builds reproducibly in CI and launches on an ARM64 Android device.
- A test fixture score can be opened by the real MuseScore model code.
- The app displays a real score rather than the placeholder staff drawing.
- A saved edited score can be reopened without data loss.
- Playback and MIDI are tested independently before being declared supported.

## Current status

The repository has the initial Qt Android shell and a GitHub Actions workflow. The first recorded CI run failed before Qt installation because the runner had JDK 11 while the installed Android SDK command-line tools required JDK 17. The workflow was corrected to set up Android SDK under JDK 17 and then use JDK 11 for Qt 5.15.2 tooling. The corrected workflow still needs a new run; no APK build or physical-device test has been confirmed.
