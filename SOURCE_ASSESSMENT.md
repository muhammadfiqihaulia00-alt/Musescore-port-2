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
- The root build enables several desktop audio backends by default: JACK, PulseAudio, ALSA, PortAudio, and PortMidi. These cannot be assumed to work unchanged on Android.
- The source has platform-specific paths for Apple, Windows/MSVC/MinGW, and Linux/BSD, but no Android-specific CMake/toolchain branch was found in the inspected root build files.
- The main application target is defined in `mscore/CMakeLists.txt`; it links desktop-oriented UI and system components. This confirms that compiling the existing desktop target unchanged is not a realistic first Android milestone.

## Porting implications
1. A dedicated Android CMake entry/configuration is needed; do not simply pass an Android ABI to the existing desktop configuration.
2. First isolate a minimal set of Qt modules and source files needed to launch and render a score.
3. Replace or disable unsupported desktop audio backends for the initial build. Android audio/MIDI should be integrated through Android-compatible backends in a later milestone.
4. Audit file dialogs, file associations, printing/PDF, WebEngine, crash reporting, telemetry, and desktop-only UI before enabling them.
5. Keep the notation model/layout code (`libmscore`) as the first reuse target, then bring in rendering and editing UI incrementally.

## Licensing
The archive includes `LICENSE.GPL` and multiple third-party license/COPYING files. Before distributing an APK, preserve the GPL notices and complete the third-party license audit for every component actually included.

## Current limitation
No Android build has been run yet. This workspace currently contains planning and source-assessment documentation only; there is no APK and no claim that the desktop application already compiles for Android.
