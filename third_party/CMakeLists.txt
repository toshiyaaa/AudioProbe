# Third-party code bundled in source form (see THIRD_PARTY.md for licenses).

# ---- pocketfft (BSD-3-Clause), header only ----
add_library(pocketfft INTERFACE)
target_include_directories(pocketfft SYSTEM INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/pocketfft)
if(NOT WIN32)
    find_package(Threads REQUIRED)
    target_link_libraries(pocketfft INTERFACE Threads::Threads)
endif()

# ---- QR Code generator library 1.8.0 (MIT) ----
add_library(qrcodegen STATIC qrcodegen/qrcodegen.cpp)
target_include_directories(qrcodegen SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/qrcodegen)
if(MSVC)
    target_compile_options(qrcodegen PRIVATE /W0)
else()
    target_compile_options(qrcodegen PRIVATE -w)
endif()

# ---- RtAudio 6.0.1 (MIT-style) ----
add_library(rtaudio STATIC rtaudio/RtAudio.cpp)
target_include_directories(rtaudio SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/rtaudio)
set_target_properties(rtaudio PROPERTIES POSITION_INDEPENDENT_CODE ON)
if(MSVC)
    target_compile_options(rtaudio PRIVATE /W0)
else()
    target_compile_options(rtaudio PRIVATE -w)
endif()

if(WIN32)
    # WASAPI, DirectSound and the manufacturers' low-latency drivers (Steinberg
    # Audio Stream I/O SDK 2.3.4, used under GPLv3: the host files only).
    target_sources(rtaudio PRIVATE asiosdk/asio.cpp asiosdk/asiodrivers.cpp asiosdk/asiolist.cpp)
    target_include_directories(rtaudio SYSTEM PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/asiosdk)
    target_compile_definitions(rtaudio PUBLIC __WINDOWS_WASAPI__ __WINDOWS_DS__ __WINDOWS_ASIO__)
    target_link_libraries(rtaudio PUBLIC ole32 winmm ksuser mfplat mfuuid wmcodecdspuuid dsound advapi32)
    # Wide-character Windows calls in RtAudio, so device names (DirectSound) arrive as
    # UTF-8 and not in the local code page. Not for the SDK files, which use char names.
    set_source_files_properties(rtaudio/RtAudio.cpp PROPERTIES COMPILE_DEFINITIONS "UNICODE;_UNICODE")
elseif(UNIX AND NOT APPLE)
    find_package(Threads REQUIRED)
    find_package(PkgConfig REQUIRED)
    target_link_libraries(rtaudio PUBLIC Threads::Threads)

    pkg_check_modules(PULSE IMPORTED_TARGET libpulse-simple libpulse)
    if(PULSE_FOUND)
        target_compile_definitions(rtaudio PUBLIC __LINUX_PULSE__)
        target_link_libraries(rtaudio PUBLIC PkgConfig::PULSE)
        message(STATUS "RtAudio: PulseAudio (PipeWire) API enabled")
    endif()

    pkg_check_modules(JACK IMPORTED_TARGET jack)
    if(JACK_FOUND)
        target_compile_definitions(rtaudio PUBLIC __UNIX_JACK__)
        target_link_libraries(rtaudio PUBLIC PkgConfig::JACK)
        message(STATUS "RtAudio: JACK API enabled")
    endif()

    pkg_check_modules(ALSA IMPORTED_TARGET alsa)
    if(ALSA_FOUND)
        target_compile_definitions(rtaudio PUBLIC __LINUX_ALSA__)
        target_link_libraries(rtaudio PUBLIC PkgConfig::ALSA)
        message(STATUS "RtAudio: ALSA API enabled")
    endif()

    if(NOT PULSE_FOUND AND NOT JACK_FOUND AND NOT ALSA_FOUND)
        message(FATAL_ERROR "No Linux audio API found (need libpulse, jack or alsa development files)")
    endif()
else()
    message(FATAL_ERROR "AudioProbe supports Windows 11 and Linux only")
endif()
