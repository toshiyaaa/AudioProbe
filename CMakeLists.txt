cmake_minimum_required(VERSION 3.21)

project(AudioProbe
    VERSION 1.0.1
    DESCRIPTION "Acoustic measurement for everyone"
    HOMEPAGE_URL "https://apps.fhs.co.jp/audioprobe/"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(AUDIOPROBE_BUILD_TESTS "Build unit tests" ON)

if(MSVC)
    add_compile_options(/utf-8)
endif()

find_package(Qt6 6.8 REQUIRED COMPONENTS Core Gui Widgets Network LinguistTools)
qt_standard_project_setup()

# Bundled third-party code keeps its own (silenced) warning level.
add_subdirectory(third_party)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()
add_subdirectory(src)

if(AUDIOPROBE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

# ---- Linux desktop integration (also used by the Flatpak build) ----
if(UNIX AND NOT APPLE)
    include(GNUInstallDirs)
    set(APP_ID io.github.toshiyaaa.AudioProbe)
    install(FILES data/${APP_ID}.desktop DESTINATION ${CMAKE_INSTALL_DATADIR}/applications)
    install(FILES data/${APP_ID}.metainfo.xml DESTINATION ${CMAKE_INSTALL_DATADIR}/metainfo)
    install(FILES assets/icon/audioprobe.svg
            DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/scalable/apps
            RENAME ${APP_ID}.svg)
    foreach(size 16 32 48 64 128 256 512)
        install(FILES assets/icon/audioprobe_${size}.png
                DESTINATION ${CMAKE_INSTALL_DATADIR}/icons/hicolor/${size}x${size}/apps
                RENAME ${APP_ID}.png)
    endforeach()
endif()
