# ---- Core library: audio + DSP, no GUI. Shared by the app and the tests. ----
add_library(audioprobe_core STATIC
    analysis/MultiSpectrum.cpp
    analysis/SoundLevels.cpp
    analysis/SplLog.cpp
    analysis/MicCompare.cpp
    analysis/ImpulseResponse.cpp
    analysis/RoomAcoustics.cpp
    analysis/Waterfall.cpp
    analysis/LevelAdvisor.cpp
    analysis/Assessment.cpp
    analysis/Assessment.h
    analysis/LevelAdvisor.h
    analysis/MultiSpectrum.h
    audio/AudioEngine.cpp
    audio/AudioEngine.h
    audio/AudioSystem.cpp
    audio/DeviceIdentity.cpp
    audio/DeviceIdentity.h
    audio/AudioSystem.h
    audio/AudioTypes.h
    audio/LevelMeters.h
    audio/SpscRingBuffer.h
    audio/StreamProcessor.cpp
    audio/StreamProcessor.h
    audio/WasapiExclusive.h
    audio/DriverPanel.h
    dsp/Averager.cpp
    dsp/Averager.h
    dsp/DelayFinder.cpp
    dsp/DelayFinder.h
    dsp/Fft.cpp
    dsp/Fft.h
    dsp/MicCorrection.cpp
    dsp/MicCorrection.h
    dsp/OctaveBands.cpp
    dsp/OctaveBands.h
    dsp/SoundLevel.cpp
    dsp/SoundLevel.h
    dsp/SpectrumAnalyzer.cpp
    dsp/SpectrumAnalyzer.h
    dsp/TransferFunction.cpp
    dsp/TransferFunction.h
    dsp/Weighting.cpp
    dsp/Weighting.h
    dsp/Window.cpp
    dsp/Window.h
    dsp/Generator.cpp
    dsp/Generator.h
)
if(WIN32)
    target_sources(audioprobe_core PRIVATE audio/WasapiExclusive.cpp audio/DriverPanelWin.cpp audio/DeviceIdentityWin.cpp)
    target_link_libraries(audioprobe_core PRIVATE avrt ole32)
else()
    target_sources(audioprobe_core PRIVATE audio/DriverPanelOther.cpp audio/DeviceIdentityOther.cpp)
endif()
target_include_directories(audioprobe_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(audioprobe_core PUBLIC rtaudio pocketfft)

# ---- Application ----
qt_add_executable(audioprobe
    app/main.cpp
    app/AudioSettings.cpp
    app/AutoTimer.cpp
    app/AutoTimer.h
    app/TimerDialog.cpp
    app/TimerDialog.h
    app/RemoteServer.cpp
    app/RemoteServer.h
    app/WebViewerDialog.cpp
    app/WebViewerDialog.h
    app/WebCertificate.cpp
    app/WebCertificate.h
    app/Firewall.h
    app/SplLogFile.cpp
    app/FlowLayout.cpp
    app/GraphZoom.cpp
    app/GraphWindow.cpp
    app/GraphWindow.h
    app/GraphIcons.cpp
    app/GraphIcons.h
    app/AboutDialog.cpp
    app/AboutDialog.h
    app/ColorPicker.cpp
    app/ColorPicker.h
    app/TransferReadout.cpp
    app/TransferReadout.h
    app/GraphZoom.h
    app/AudioSettings.h
    app/AudioSettingsDialog.cpp
    app/AudioSettingsDialog.h
    app/ChannelPanel.cpp
    app/ChannelPanel.h
    app/DevicePicker.cpp
    app/DevicePicker.h
    app/FirstRunWizard.cpp
    app/FirstRunWizard.h
    app/GeneratorPanel.cpp
    app/GeneratorPanel.h
    app/HelpButton.cpp
    app/ImpulsePanel.cpp
    app/TimeGraph.cpp
    app/WavFile.cpp
    app/WaterfallView.cpp
    app/HelpButton.h
    app/HelpTexts.cpp
    app/HelpTexts.h
    app/Language.cpp
    app/Language.h
    app/MicCompareDialog.cpp
    app/MicDialog.cpp
    app/PurposeDialog.cpp
    app/MicDialog.h
    app/MicProfile.cpp
    app/MicProfile.h
    app/ResponseEditor.cpp
    app/ResponseEditor.h
    app/ResponseTracerDialog.cpp
    app/ResponseTracerDialog.h
    app/SplCalibrationDialog.cpp
    app/SplCalibrationDialog.h
    app/MainWindow.cpp
    app/MainWindow.h
    app/RtaPanel.cpp
    app/SplLogDialog.cpp
    app/SplPanel.cpp
    app/RtaPanel.h
    app/SpectrogramView.cpp
    app/SpectrogramView.h
    app/SpectrumView.cpp
    app/SpectrumView.h
    app/Theme.cpp
    app/Theme.h
    app/TraceFile.cpp
    app/TraceFile.h
    app/TracesPanel.cpp
    app/TraceTools.cpp
    app/SessionFile.cpp
    app/Snapshot.cpp
    app/SnapshotBar.cpp
    app/CustomPanel.cpp
    app/GraphArranger.cpp
    app/AssessmentText.cpp
    app/AssessmentText.h
    app/Report.cpp
    app/TracesPanel.h
    app/TransferPanel.cpp
    app/TransferPanel.h
)
target_link_libraries(audioprobe PRIVATE audioprobe_core qrcodegen Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Network)
target_compile_definitions(audioprobe PRIVATE
    AUDIOPROBE_VERSION="${PROJECT_VERSION}"
    AUDIOPROBE_HOMEPAGE="${PROJECT_HOMEPAGE_URL}"
    AUDIOPROBE_VERSION_MAJOR=${PROJECT_VERSION_MAJOR}
    AUDIOPROBE_VERSION_MINOR=${PROJECT_VERSION_MINOR}
    AUDIOPROBE_VERSION_PATCH=${PROJECT_VERSION_PATCH})

qt_add_resources(audioprobe "app_resources"
    PREFIX "/"
    BASE ${CMAKE_SOURCE_DIR}
    FILES
        ${CMAKE_SOURCE_DIR}/assets/icon/audioprobe_256.png
        ${CMAKE_SOURCE_DIR}/assets/icon/audioprobe_64.png
        ${CMAKE_SOURCE_DIR}/resources/ui/chevron-down.png
        ${CMAKE_SOURCE_DIR}/resources/ui/chevron-down@2x.png
        ${CMAKE_SOURCE_DIR}/resources/ui/chevron-up.png
        ${CMAKE_SOURCE_DIR}/resources/ui/chevron-up@2x.png
        ${CMAKE_SOURCE_DIR}/resources/ui/check.png
        ${CMAKE_SOURCE_DIR}/resources/ui/check@2x.png
        ${CMAKE_SOURCE_DIR}/LICENSE
        ${CMAKE_SOURCE_DIR}/THIRD_PARTY.md
)

# The web viewer's page (served by app/RemoteServer).
qt_add_resources(audioprobe "web_resources"
    PREFIX "/web"
    BASE ${CMAKE_SOURCE_DIR}/resources/web
    FILES
        ${CMAKE_SOURCE_DIR}/resources/web/index.html
        ${CMAKE_SOURCE_DIR}/resources/web/app.js
        ${CMAKE_SOURCE_DIR}/resources/web/app.css
)

# UI language: English is the source language; Japanese is translated.
qt_add_translations(audioprobe
    TS_FILES ${CMAKE_SOURCE_DIR}/translations/audioprobe_ja.ts
    RESOURCE_PREFIX "/i18n"
    LUPDATE_OPTIONS -no-obsolete)

# Web viewer: certificate and firewall by platform.
if(WIN32)
    target_sources(audioprobe PRIVATE app/WebCertificateWin.cpp app/FirewallWin.cpp)
    target_link_libraries(audioprobe PRIVATE crypt32 ncrypt)
else()
    find_package(OpenSSL 3 REQUIRED COMPONENTS Crypto)
    target_sources(audioprobe PRIVATE app/WebCertificateOpenSsl.cpp app/FirewallOther.cpp)
    target_link_libraries(audioprobe PRIVATE OpenSSL::Crypto)
endif()

if(WIN32)
    set_target_properties(audioprobe PROPERTIES WIN32_EXECUTABLE TRUE OUTPUT_NAME "AudioProbe")
    target_sources(audioprobe PRIVATE ${CMAKE_SOURCE_DIR}/resources/windows/audioprobe.rc)
endif()

# The user manual (HTML, English and Japanese), opened from Help → User manual.
add_custom_command(TARGET audioprobe POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/docs/manual $<TARGET_FILE_DIR:audioprobe>/manual)

if(UNIX AND NOT APPLE)
    include(GNUInstallDirs)
    install(TARGETS audioprobe RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR})
    install(DIRECTORY ${CMAKE_SOURCE_DIR}/docs/manual/ DESTINATION ${CMAKE_INSTALL_DATADIR}/audioprobe/manual)
endif()
