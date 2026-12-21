# Android port workspace

This directory is reserved for the Android application shell and platform-specific integration.

The first implementation milestone is a minimal Qt for Android launcher. Do not add guessed Qt/Gradle versions until the source and dependency inventory confirms a compatible toolchain.

Planned structure:
- `app/` — Android application entry point and packaging.
- `cmake/` — Android-specific CMake helpers and toolchain configuration.
- `docs/` — device testing and build instructions.

No APK has been built yet.
