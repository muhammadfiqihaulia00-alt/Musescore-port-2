# MuseScore 3.6.2 Android Port

## Goal
Create an Android-native application based on the MuseScore 3.6.2 codebase, preserving the notation engine and score compatibility while adapting the desktop application experience for touch devices.

## Current status
- [x] Confirm repository access and create `android-port/bootstrap`.
- [ ] Inventory the exact 3.6.2 source archive and its third-party dependencies.
- [ ] Identify Qt modules and desktop-only code that block Android builds.
- [ ] Establish a reproducible Android build using a pinned Qt for Android, Android SDK, NDK, CMake, and Gradle toolchain.
- [ ] Build a minimal Android application shell.
- [ ] Integrate score loading, rendering, and page/continuous view.
- [ ] Adapt touch interaction, selection, note entry, palettes, and dialogs.
- [ ] Adapt audio playback, MIDI, file access, and permissions.
- [ ] Add automated build checks and test on a physical Android device.

## Technical approach
1. Keep upstream MuseScore sources isolated and document the exact upstream version/commit and local patches.
2. Start with the smallest Android target: launch the app, open a score, and render it.
3. Port features in layers rather than attempting to compile the full desktop application unchanged.
4. Use Qt for Android only after confirming that the required Qt modules and dependencies are available for the chosen Android ABI.
5. Keep Android-specific code in a dedicated platform layer and avoid modifying notation-engine behavior unless necessary.
6. Produce signed release builds only after debug builds and device tests are stable.

## Important constraints
- The Windows MSI is an installer and is not a source input for the Android port.
- The source archive must be inspected before selecting build flags or claiming compatibility.
- This is a substantial native port, not a direct conversion of the Windows executable.
- Preserve MuseScore and third-party license notices. Review the source tree's license files before redistribution.

## Initial target
A debug APK that launches on Android and can open and display a MusicXML or MuseScore score. Editing and playback follow as separate milestones.
