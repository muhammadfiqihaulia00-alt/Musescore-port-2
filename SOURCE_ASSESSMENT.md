# Source assessment: MuseScore 3.6.2

## Archive verification
- Input: `MuseScore-3.6.2.zip`
- ZIP entries: 7,792
- Total uncompressed size: approximately 288.9 MB
- Root directory: `MuseScore-3.6.2/`
- Key files present: root `CMakeLists.txt`, `README.md`, `LICENSE.GPL`, `mscore/CMakeLists.txt`, and `libmscore/CMakeLists.txt`.
- The archive is source code, not a prebuilt Android project.

## Build-system findings
- The root CMake project requires `qmake` and configures Qt 5 with a minimum version of 5.8.0 when the scripting interface is enabled.
- The checked-in Qt finder requests a broad desktop-oriented module set, including Widgets, PrintSupport, OpenGL, Help, LinguistTools, and (by default) WebEngine modules.
- The root build enables desktop audio backends by default: JACK, PulseAudio, ALSA, PortAudio, and PortMidi.
- The root build contains platform-specific Apple, Windows/MSVC/MinGW, and Linux/BSD paths. The inspected build graph has no complete Android application target.
- `mscore/CMakeLists.txt` builds the desktop Qt Widgets application and an inspector shared-library plugin.
- A few source files contain `Q_OS_ANDROID` conditionals, but those do not constitute an Android build system.

## Porting implications
1. A dedicated Android build path is needed; do not simply pass an Android ABI to the existing desktop configuration.
2. First isolate the reusable notation model/layout code from desktop windows, plugins, and platform services.
3. Replace or disable unsupported desktop audio backends for the initial Android build.
4. Audit file dialogs, printing/PDF, WebEngine, crash reporting, telemetry, and desktop-only UI before enabling them.
5. Integrate Android audio/MIDI after score display is stable.

## Licensing
The archive includes `LICENSE.GPL` and multiple third-party license/COPYING files. Preserve notices and complete the third-party license audit for every component included in a distributed APK.

## Current implementation status
The repository now contains a separate Qt 5.15.2 Android ARM64 shell project, a Qt Widgets score-preview screen, an Android manifest, and a GitHub Actions workflow intended to package a debug APK. This shell is not yet connected to the MuseScore source tree. No successful APK build or device test has been recorded.
