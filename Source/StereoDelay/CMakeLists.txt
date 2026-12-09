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

    project(FxmeStereoDelay VERSION ${FXMEFX_VERSION_NUMBER})

    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/Dependencies.cmake)
endif()

juce_add_plugin(FxmeStereoDelay
    COMPANY_NAME                "FX-Mechanics"
    COMPANY_WEBSITE             "www.fx-mechanics.com"
    PLUGIN_MANUFACTURER_CODE    FXME
    PLUGIN_CODE                 SDEL
    FORMATS                     VST3 AU
    PRODUCT_NAME                "FxmeStereoDelay"
    DESCRIPTION                 "FX-Mechanics Stereo Delay"
    IS_SYNTH                    FALSE
    # MIDI in feeds the "MIDI note" delay mode (the line is tuned to the last
    # note played). NOTE: an AU of type kAudioUnitType_Effect cannot receive
    # MIDI at all, so that mode works in VST3 and Standalone but not yet in the
    # AU — making it work there means AU_MAIN_TYPE kAudioUnitType_MusicEffect,
    # which changes the AU's identity and drops it out of existing sessions.
    NEEDS_MIDI_INPUT            TRUE
    NEEDS_MIDI_OUTPUT           FALSE
    IS_MIDI_EFFECT              FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES             Fx Delay
    BUNDLE_ID                   "com.FXMechanics.FxmeStereoDelay"
)

target_sources(FxmeStereoDelay PRIVATE
    PluginProcessor.cpp
    PluginEditor.cpp
    StereoDelay.cpp
    StereoDelayComponent.cpp
)

target_include_directories(FxmeStereoDelay PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

juce_generate_juce_header(FxmeStereoDelay)

target_compile_definitions(FxmeStereoDelay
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
fxmefx_add_module_presets(FxmeStereoDelay StereoDelay)

target_link_libraries(FxmeStereoDelay
    PRIVATE
        FxmeCommonBinaryData
        FxmeTools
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

# CLAP, beside VST3 and AU (clap-juce-extensions; see fxmetools_add_clap
# in FxmeTools.cmake). The ID is permanent once released.
fxmetools_add_clap(FxmeStereoDelay
    ID       "com.fx-mechanics.FxmeStereoDelay"
    FEATURES audio-effect delay stereo)

# ── Pure Data external ────────────────────────────────────────────────────────
include(${CMAKE_CURRENT_LIST_DIR}/../PdCommon/PdExternal.cmake)
fxme_add_pd_external(FxmeStereoDelay_pd
    LIBNAME   fxmestereodelay~
    SOURCES
        PdMain.cpp
        PluginProcessor.cpp
        StereoDelay.cpp
    INCLUDES
        ${CMAKE_CURRENT_SOURCE_DIR}
        # StereoDelay.cpp/.h use header-only <FxmeTools/dsp/Biquad.h>.
        ${FXMETOOLS_ROOT}
    DEFINES
        JucePlugin_Name="FxmeStereoDelay"
)
