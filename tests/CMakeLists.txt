# Plain C++ unit tests, run with `ctest`. No GUI, no audio hardware needed.
foreach(name test_ringbuffer test_fft test_generator test_meters test_spectrum test_transfer test_soundlevel test_soundlevels test_spllog test_miccompare test_room test_leveladvisor test_assessment test_deviceidentity)
    add_executable(${name} ${name}.cpp)
    target_link_libraries(${name} PRIVATE audioprobe_core)
    add_test(NAME ${name} COMMAND ${name})
endforeach()

# GUI safety test (no screen needed).
add_executable(test_generator_panel test_generator_panel.cpp ${CMAKE_SOURCE_DIR}/src/app/GeneratorPanel.cpp
    ${CMAKE_SOURCE_DIR}/src/app/GeneratorPanel.h
    ${CMAKE_SOURCE_DIR}/src/app/Theme.cpp
    ${CMAKE_SOURCE_DIR}/src/app/HelpButton.cpp ${CMAKE_SOURCE_DIR}/src/app/HelpButton.h
    ${CMAKE_SOURCE_DIR}/src/app/HelpTexts.cpp)
set_target_properties(test_generator_panel PROPERTIES AUTOMOC ON)
target_link_libraries(test_generator_panel PRIVATE audioprobe_core Qt6::Widgets)
add_test(NAME test_generator_panel COMMAND test_generator_panel)
set_tests_properties(test_generator_panel PROPERTIES ENVIRONMENT "QT_QPA_PLATFORM=offscreen")

# Trace files: compatibility with the saved samples in fixtures/.
add_executable(test_tracefile test_tracefile.cpp ${CMAKE_SOURCE_DIR}/src/app/TraceFile.cpp
    ${CMAKE_SOURCE_DIR}/src/app/TraceFile.h)
set_target_properties(test_tracefile PROPERTIES AUTOMOC ON)
target_include_directories(test_tracefile PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_definitions(test_tracefile PRIVATE AUDIOPROBE_FIXTURES="${CMAKE_CURRENT_SOURCE_DIR}/fixtures")
target_link_libraries(test_tracefile PRIVATE Qt6::Core Qt6::Gui)
add_test(NAME test_tracefile COMMAND test_tracefile)

# Microphone files and calibration text files.
add_executable(test_micfile test_micfile.cpp ${CMAKE_SOURCE_DIR}/src/app/MicProfile.cpp
    ${CMAKE_SOURCE_DIR}/src/app/MicProfile.h)
set_target_properties(test_micfile PROPERTIES AUTOMOC ON)
target_include_directories(test_micfile PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_definitions(test_micfile PRIVATE AUDIOPROBE_FIXTURES="${CMAKE_CURRENT_SOURCE_DIR}/fixtures")
target_link_libraries(test_micfile PRIVATE audioprobe_core Qt6::Core)
add_test(NAME test_micfile COMMAND test_micfile)

# Trace export, import, average and difference.
add_executable(test_tracetools test_tracetools.cpp ${CMAKE_SOURCE_DIR}/src/app/TraceTools.cpp
    ${CMAKE_SOURCE_DIR}/src/app/TraceFile.cpp ${CMAKE_SOURCE_DIR}/src/app/TraceFile.h
    ${CMAKE_SOURCE_DIR}/src/app/MicProfile.cpp ${CMAKE_SOURCE_DIR}/src/app/MicProfile.h)
set_target_properties(test_tracetools PROPERTIES AUTOMOC ON)
target_include_directories(test_tracetools PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_tracetools PRIVATE audioprobe_core Qt6::Core Qt6::Gui)
add_test(NAME test_tracetools COMMAND test_tracetools)

# Sessions: settings and traces saved together.
add_executable(test_session test_session.cpp ${CMAKE_SOURCE_DIR}/src/app/SessionFile.cpp
    ${CMAKE_SOURCE_DIR}/src/app/TraceFile.cpp ${CMAKE_SOURCE_DIR}/src/app/TraceFile.h)
set_target_properties(test_session PROPERTIES AUTOMOC ON)
target_include_directories(test_session PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_session PRIVATE Qt6::Core Qt6::Gui)
add_test(NAME test_session COMMAND test_session)

# The timer (no screen, no audio: the work is done by test hooks).
add_executable(test_autotimer test_autotimer.cpp ${CMAKE_SOURCE_DIR}/src/app/AutoTimer.cpp
    ${CMAKE_SOURCE_DIR}/src/app/AutoTimer.h)
set_target_properties(test_autotimer PROPERTIES AUTOMOC ON)
target_include_directories(test_autotimer PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_autotimer PRIVATE Qt6::Core)
add_test(NAME test_autotimer COMMAND test_autotimer)

# The web viewer's server (local network only, no screen).
add_executable(test_remoteserver test_remoteserver.cpp ${CMAKE_SOURCE_DIR}/src/app/RemoteServer.cpp
    ${CMAKE_SOURCE_DIR}/src/app/RemoteServer.h ${CMAKE_SOURCE_DIR}/src/app/WebCertificate.cpp)
set_target_properties(test_remoteserver PROPERTIES AUTOMOC ON)
target_include_directories(test_remoteserver PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_remoteserver PRIVATE Qt6::Core Qt6::Network)
if(WIN32)
    target_sources(test_remoteserver PRIVATE ${CMAKE_SOURCE_DIR}/src/app/WebCertificateWin.cpp)
    target_link_libraries(test_remoteserver PRIVATE crypt32 ncrypt)
else()
    find_package(OpenSSL 3 REQUIRED COMPONENTS Crypto)
    target_sources(test_remoteserver PRIVATE ${CMAKE_SOURCE_DIR}/src/app/WebCertificateOpenSsl.cpp)
    target_link_libraries(test_remoteserver PRIVATE OpenSSL::Crypto)
endif()
add_test(NAME test_remoteserver COMMAND test_remoteserver)

# Snapshots: saving, opening and comparing.
add_executable(test_snapshot test_snapshot.cpp ${CMAKE_SOURCE_DIR}/src/app/Snapshot.cpp
    ${CMAKE_SOURCE_DIR}/src/app/Snapshot.h ${CMAKE_SOURCE_DIR}/src/app/Report.cpp
    ${CMAKE_SOURCE_DIR}/src/app/AssessmentText.cpp ${CMAKE_SOURCE_DIR}/src/app/AssessmentText.h)
set_target_properties(test_snapshot PROPERTIES AUTOMOC ON)
target_include_directories(test_snapshot PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_link_libraries(test_snapshot PRIVATE audioprobe_core Qt6::Core Qt6::Gui Qt6::Widgets)
add_test(NAME test_snapshot COMMAND test_snapshot)
