# MuseScore 3.6.2 Android Port

## Goal
Port the MuseScore 3.6.2 C++/Qt application to Android while preserving score compatibility and adapting the interface and platform services for touch devices.

## Verified starting point
The supplied ZIP has 7,792 entries and expands to approximately 288.9 MB. It contains the MuseScore 3.6.2 CMake source tree, including the root build files, `mscore`, `libmscore`, and GPL license material. See [SOURCE_ASSESSMENT.md](SOURCE_ASSESSMENT.md).

## Milestones
- [x] Confirm GitHub write access and create `android-port/bootstrap`.
- [x] Verify the uploaded source archive and inspect the root CMake/Qt configuration.
- [x] Record the first Android porting assessment.
- [ ] Inspect the full source tree for platform-specific APIs and build dependencies.
- [ ] Select and pin a compatible Qt for Android release, Android SDK, NDK, CMake, and Gradle toolchain.
- [ ] Create a dedicated Android build configuration and minimal application shell.
- [ ] Build a debug APK that launches on a physical Android device.
- [ ] Integrate score loading and notation rendering.
- [ ] Adapt touch editing, note entry, palettes, and dialogs.
- [ ] Integrate Android audio playback and MIDI input/output.
- [ ] Add automated builds, device tests, and license notices.

## Engineering approach
1. Reuse the notation model/layout code where possible; do not attempt to compile the desktop target unchanged.
2. Keep Android platform code and patches isolated from upstream source.
3. Begin with launch + open score + render. Add editing and playback in separate stages.
4. Pin dependencies only after checking the source's actual requirements and Android support.
5. Keep a reproducible CI build so source compilation can happen remotely; the user should not need a PC.

## Important facts
- The Windows MSI is not used to produce an Android app.
- The existing CMake setup requires Qt 5 and enables desktop-oriented modules/backends by default; it has no Android-specific build path in the inspected root files.
- No APK has been built yet.
- Preserve MuseScore's GPLv2 notices and the licenses of all bundled third-party components before redistribution.
