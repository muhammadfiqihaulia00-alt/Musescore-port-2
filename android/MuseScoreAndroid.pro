QT += widgets
CONFIG += c++11
TEMPLATE = app
TARGET = MuseScoreAndroid
VERSION = 0.1.0

SOURCES += main.cpp

# First device target: modern 64-bit Android phones.
ANDROID_ABIS = arm64-v8a
ANDROID_MIN_SDK_VERSION = 23
ANDROID_TARGET_SDK_VERSION = 31
ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android

DEFINES += QT_DEPRECATED_WARNINGS
