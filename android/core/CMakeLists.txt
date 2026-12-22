cmake_minimum_required(VERSION 3.16)
project(MuseScoreAndroidCore LANGUAGES C CXX)

if(NOT DEFINED MUSESCORE_SOURCE_DIR)
    message(FATAL_ERROR "MUSESCORE_SOURCE_DIR must point to the pinned MuseScore 3.6.2 source tree")
endif()

set(MUSESCORE_SOURCE_DIR "${MUSESCORE_SOURCE_DIR}" CACHE PATH "MuseScore 3.6.2 source tree")
set(PROJECT_SOURCE_DIR "${MUSESCORE_SOURCE_DIR}")
set(PROJECT_BINARY_DIR "${CMAKE_BINARY_DIR}")

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(PCH_INCLUDE "-include ${CMAKE_CURRENT_SOURCE_DIR}/android_all.h")

find_package(Qt5Core 5.15.2 REQUIRED)
find_package(Qt5Gui 5.15.2 REQUIRED)
find_package(Qt5Xml 5.15.2 REQUIRED)
find_package(Qt5XmlPatterns 5.15.2 REQUIRED)
find_package(Qt5Svg 5.15.2 REQUIRED)
find_package(Qt5Widgets 5.15.2 REQUIRED)
find_package(Qt5Network 5.15.2 REQUIRED)
find_package(Qt5Concurrent 5.15.2 REQUIRED)
find_package(Qt5PrintSupport 5.15.2 REQUIRED)

# The upstream library CMake file expects these desktop-build helper macros.
# Android uses normal compiler includes instead of the upstream desktop PCH.
macro(xcode_pch target header)
endmacro()
macro(vstudio_pch target)
endmacro()

configure_file(
    "${MUSESCORE_SOURCE_DIR}/build/config.h.in"
    "${CMAKE_BINARY_DIR}/config.h"
)
configure_file(
    "${MUSESCORE_SOURCE_DIR}/all.h"
    "${CMAKE_BINARY_DIR}/all.h"
    COPYONLY
)

add_custom_target(mops1)
add_custom_target(mops2)

add_subdirectory("${MUSESCORE_SOURCE_DIR}/thirdparty/freetype" "${CMAKE_BINARY_DIR}/thirdparty/freetype")

set(MUSESCORE_FULL_PCH_INCLUDE "${PCH_INCLUDE}")
set(PCH_INCLUDE "-include ${CMAKE_CURRENT_SOURCE_DIR}/android_qzip.h")
add_subdirectory("${MUSESCORE_SOURCE_DIR}/thirdparty/qzip" "${CMAKE_BINARY_DIR}/thirdparty/qzip")
set(PCH_INCLUDE "${MUSESCORE_FULL_PCH_INCLUDE}")

add_subdirectory("${MUSESCORE_SOURCE_DIR}/global" "${CMAKE_BINARY_DIR}/global")
add_subdirectory("${MUSESCORE_SOURCE_DIR}/libmscore" "${CMAKE_BINARY_DIR}/libmscore")

target_include_directories(libmscore PUBLIC
    "${MUSESCORE_SOURCE_DIR}"
    "${MUSESCORE_SOURCE_DIR}/global"
    "${MUSESCORE_SOURCE_DIR}/thirdparty"
    "${MUSESCORE_SOURCE_DIR}/thirdparty/dtl"
    "${MUSESCORE_SOURCE_DIR}/thirdparty/qzip"
    "${MUSESCORE_SOURCE_DIR}/thirdparty/freetype/include"
    "${CMAKE_BINARY_DIR}/thirdparty/freetype/include"
    "${CMAKE_BINARY_DIR}/include"
    "${MUSESCORE_SOURCE_DIR}/awl"
    "${CMAKE_BINARY_DIR}"
)

# QZip inherits the Android precompiled header, which includes the same Qt
# module headers as libmscore. Link the imported targets so their include paths
# are available while qzip.cpp is compiled.
target_link_libraries(qzip PUBLIC
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Xml
    Qt5::XmlPatterns
    Qt5::Svg
    Qt5::Network
    Qt5::Concurrent
    Qt5::PrintSupport
    z
)

target_link_libraries(libmscore PUBLIC
    global
    qzip
    mscore_freetype
    Qt5::Core
    Qt5::Gui
    Qt5::Xml
    Qt5::XmlPatterns
    Qt5::Svg
    Qt5::Widgets
    Qt5::Network
    Qt5::Concurrent
    Qt5::PrintSupport
)

message(STATUS "MuseScore 3.6.2 notation engine Android target configured")
