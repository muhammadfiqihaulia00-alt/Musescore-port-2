QT += widgets concurrent network printsupport xmlpatterns svg xml
CONFIG += c++11
TEMPLATE = app
TARGET = MuseScoreAndroid
VERSION = 0.2.0

MUSESCORE_SOURCE_DIR = $$PWD/../upstream/MuseScore
MUSESCORE_BUILD_DIR = $$PWD/../build-core

INCLUDEPATH += \
    $$MUSESCORE_SOURCE_DIR \
    $$MUSESCORE_SOURCE_DIR/global \
    $$MUSESCORE_SOURCE_DIR/libmscore \
    $$MUSESCORE_SOURCE_DIR/thirdparty \
    $$MUSESCORE_SOURCE_DIR/thirdparty/dtl \
    $$MUSESCORE_SOURCE_DIR/thirdparty/qzip \
    $$MUSESCORE_SOURCE_DIR/thirdparty/freetype/include \
    $$MUSESCORE_SOURCE_DIR/audio/midi \
    $$MUSESCORE_SOURCE_DIR/mscore \
    $$MUSESCORE_BUILD_DIR \
    $$MUSESCORE_BUILD_DIR/include \
    $$MUSESCORE_BUILD_DIR/thirdparty/freetype/include

SOURCES += \
    main.cpp \
    android_support.cpp \
    $$MUSESCORE_SOURCE_DIR/audio/midi/event.cpp \
    $$MUSESCORE_SOURCE_DIR/mscore/preferences.cpp

LIBS += \
    $$MUSESCORE_BUILD_DIR/libmscore/liblibmscore.a \
    $$MUSESCORE_BUILD_DIR/thirdparty/qzip/libqzip.a \
    $$MUSESCORE_BUILD_DIR/global/libglobal.a \
    $$MUSESCORE_BUILD_DIR/thirdparty/freetype/libmscore_freetype.a \
    -lz

RESOURCES += \
    $$MUSESCORE_SOURCE_DIR/mscore/musescore.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-Leland.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-Edwin.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-MScore.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-Gootville.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-Bravura.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-MuseJazz.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-Campania.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-FreeSerif.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-Free.qrc \
    $$MUSESCORE_SOURCE_DIR/mscore/musescorefonts-Petaluma.qrc

ANDROID_ABIS = arm64-v8a
ANDROID_MIN_SDK_VERSION = 23
ANDROID_PLATFORM = android-23
ANDROID_TARGET_SDK_VERSION = 31
ANDROID_PACKAGE_SOURCE_DIR = $$PWD/android

QMAKE_CXXFLAGS += -include QtWidgets/QComboBox -include QtWidgets/QApplication -include QtGui/QTextCursor -include QtGui/QPainterPath -include QtCore/QFile -include QtCore/QFileInfo -include QtCore/QVariant -include QtCore/QQueue -include QtCore/QSet -include QtCore/QRectF -include QtCore/QXmlStreamReader -include QtCore/QTextStream -include QtCore/QDir -include QtCore/QSettings -include QtCore/QStandardPaths -include QtGui/QPaintDevice -include QtGui/QPaintEngine -include QtGui/QPainter -include set -include array

DEFINES += QT_DEPRECATED_WARNINGS
