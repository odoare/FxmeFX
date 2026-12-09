cmake_minimum_required(VERSION 3.22)

if(NOT COMMAND juce_add_plugin)
    include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/FxmeVersion.cmake)

    # Both of these must be set before project(): the compiler probes run
    # there, so a later CMAKE_OSX_ARCHITECTURES gives a single-slice build.
    # 10.13 rather than 11.0 — 11.0 silently excludes Catalina.
    if(APPLE)
        set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum macOS deployment version")
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Target architectures")
    endif()

    project(FxmeCab VERSION ${FXMEFX_VERSION_NUMBER})

    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/Dependencies.cmake)
endif()

juce_add_plugin(FxmeCab
    COMPANY_NAME                "FX-Mechanics"
    COMPANY_WEBSITE             "www.fx-mechanics.com"
    PLUGIN_MANUFACTURER_CODE    FXME
    PLUGIN_CODE                 CABN
    FORMATS                     VST3 AU
    PRODUCT_NAME                "FxmeCab"
    DESCRIPTION                 "FX-Mechanics Cab IR loader"
    IS_SYNTH                    FALSE
    NEEDS_MIDI_INPUT            FALSE
    NEEDS_MIDI_OUTPUT           FALSE
    IS_MIDI_EFFECT              FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES             Fx Distortion
    BUNDLE_ID                   "com.FXMechanics.FxmeCab"
)

# Embed every cabinet impulse response as binary data so the plugin ships
# self-contained. The processor scans BinaryData at startup and lists every
# .wav resource it finds, so adding/removing a file here automatically
# updates the in-plugin selector.
juce_add_binary_data(FxmeCabBinaryData SOURCES
    "IR/2off-pres5.wav"
    "IR/Allure_67_Brit_Greenback.wav"
    "IR/Allure_90s_Cali_V30.wav"
    "IR/AnnihilatorFeast.wav"
    "IR/Brohymn Mesa 4x12 SM57 V30 1.wav"
    "IR/Brohymn-Mesa-4x12-SM57-V30-5.wav"
    "IR/Cenzo Celestion V30 Mix.wav"
    "IR/Excalibur 1 - Bright1, a.wav"
    "IR/Excalibur 2 - Dark3, b.wav"
    "IR/GuitarHack JJ CENTRE45 0.wav"
    "IR/GuitarHack JJ FRED45 0.wav"
    "IR/KornKorn.wav"
    "IR/Marshall1960A-G12Ms-M160-CapEdge-3in.wav"
    "IR/Marshall1960A-G12Ms-SM57-Cap-0in.wav"
    "IR/NewmannU87 0_dc.wav"
    "IR/OH 412 MES-ST V60 421-04.wav"
    "IR/OH 412 MES-ST V60 57-00.wav"
    "IR/ShureSM57_0_dc.wav"
    "IR/s-preshigh.wav"
)

# Embedded WAV byte arrays don't benefit from optimisation/LTO and can blow
# up RAM during compile — disable both for the binary-data target only.
set_target_properties(FxmeCabBinaryData PROPERTIES
    INTERPROCEDURAL_OPTIMIZATION OFF)
target_compile_options(FxmeCabBinaryData PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:-O0 -fno-lto>
    $<$<CXX_COMPILER_ID:MSVC>:/Od>)

target_sources(FxmeCab PRIVATE
    PluginProcessor.cpp
    PluginEditor.cpp
    Cab.cpp
    CabComponent.cpp
    # WDL convolution + FFT + resampling are compiled in by fxmetools_attach()
    # below (sourced from FxmeTools' WDL submodule).
)

target_include_directories(FxmeCab PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

juce_generate_juce_header(FxmeCab)

target_compile_definitions(FxmeCab
    PUBLIC
        JUCE_STRICT_REFCOUNTEDPOINTER=1
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
)

include(${CMAKE_CURRENT_SOURCE_DIR}/../Common/CommonAssets.cmake)

# Factory presets of the effect (Presets/*.xml), shared with every plugin
# embedding it; see Common/EffectPresets.h.
include(${CMAKE_CURRENT_SOURCE_DIR}/../../cmake/FxmeModulePresets.cmake)
fxmefx_add_module_presets(FxmeCab Cab)

target_link_libraries(FxmeCab
    PRIVATE
        FxmeCabBinaryData
        FxmeCommonBinaryData
        juce::juce_audio_basics
        juce::juce_audio_devices
        juce::juce_audio_formats
        juce::juce_audio_plugin_client
        juce::juce_audio_processors
        juce::juce_audio_utils
        juce::juce_core
        juce::juce_data_structures
        juce::juce_dsp
        juce::juce_events
        juce::juce_graphics
        juce::juce_gui_basics
        juce::juce_gui_extra
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

# Links the FxmeTools module and compiles the WDL convolution engine
# (convoengine.cpp/fft.c/resample.cpp) used via <convoengine.h>/<resample.h>.
fxmetools_attach(FxmeCab)

# CLAP, beside VST3 and AU (clap-juce-extensions; see fxmetools_add_clap
# in FxmeTools.cmake). The ID is permanent once released.
fxmetools_add_clap(FxmeCab
    ID       "com.fx-mechanics.FxmeCab"
    FEATURES audio-effect distortion stereo)

# ── Pure Data external ────────────────────────────────────────────────────────
# Reuses the same FxmeCabBinaryData target as the VST build, so the Pd
# external ships the full cabinet IR collection without any file picker. The
# user-IR slot is hidden in the Pd build (FXME_PD_BUILD in Cab::addParameters).
include(${CMAKE_CURRENT_LIST_DIR}/../PdCommon/PdExternal.cmake)
fxme_add_pd_external(FxmeCab_pd
    LIBNAME   fxmecab~
    SOURCES
        PdMain.cpp
        PluginProcessor.cpp
        Cab.cpp
        ${FXMETOOLS_WDL_DIR}/convoengine.cpp
        ${FXMETOOLS_WDL_DIR}/fft.c
        ${FXMETOOLS_WDL_DIR}/resample.cpp
        ${FXMETOOLS_MODULE_DIR}/presets/EmbeddedAudio.cpp
    INCLUDES
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${FXMETOOLS_ROOT}
        ${FXMETOOLS_WDL_DIR}
    DEFINES
        JucePlugin_Name="FxmeCab"
    LINK_LIBRARIES
        FxmeCabBinaryData
)
