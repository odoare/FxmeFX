cmake_minimum_required(VERSION 3.22)

# When building this plugin standalone, set up the project and pull in JUCE +
# FxmeTools. When included via the root FxmeFX CMakeLists.txt, the parent
# has already done that — skip to keep targets unique.
if(NOT COMMAND juce_add_plugin)
    include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/FxmeVersion.cmake)

    # Both of these must be set before project(): the compiler probes run
    # there, so a later CMAKE_OSX_ARCHITECTURES gives a single-slice build.
    # 10.13 rather than 11.0 — 11.0 silently excludes Catalina.
    if(APPLE)
        set(CMAKE_OSX_DEPLOYMENT_TARGET "10.13" CACHE STRING "Minimum macOS deployment version")
        set(CMAKE_OSX_ARCHITECTURES "arm64;x86_64" CACHE STRING "Target architectures")
    endif()

    project(FxmeCompressor VERSION ${FXMEFX_VERSION_NUMBER})

    set(CMAKE_CXX_STANDARD 17)
    set(CMAKE_CXX_STANDARD_REQUIRED ON)

    include(${CMAKE_CURRENT_LIST_DIR}/../../cmake/Dependencies.cmake)
endif()

juce_add_plugin(FxmeCompressor
    COMPANY_NAME                "FX-Mechanics"
    COMPANY_WEBSITE             "www.fx-mechanics.com"
    PLUGIN_MANUFACTURER_CODE    FXME
    PLUGIN_CODE                 COMP
    FORMATS                     VST3 AU
    PRODUCT_NAME                "FxmeCompressor"
    DESCRIPTION                 "FX-Mechanics Compressor"
    IS_SYNTH                    FALSE
    NEEDS_MIDI_INPUT            FALSE
    NEEDS_MIDI_OUTPUT           FALSE
    IS_MIDI_EFFECT              FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    VST3_CATEGORIES             Fx Dynamics
    BUNDLE_ID                   "com.FXMechanics.FxmeCompressor"
)

target_sources(FxmeCompressor PRIVATE
    PluginProcessor.cpp
    PluginEditor.cpp
    Compressor.cpp
    CompressorComponent.cpp
)

target_include_directories(FxmeCompressor PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    # VuMeter/VuMeterComponent now live in FxmeTools; ../VuMeter holds thin
    # re-export shims kept for source/API compatibility.
    ${CMAKE_CURRENT_SOURCE_DIR}/../VuMeter
)

# Generate a JuceHeader.h for the target (replaces the Projucer-generated JuceLibraryCode/)
juce_generate_juce_header(FxmeCompressor)

target_compile_definitions(FxmeCompressor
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
fxmefx_add_module_presets(FxmeCompressor Compressor)

target_link_libraries(FxmeCompressor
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
fxmetools_add_clap(FxmeCompressor
    ID       "com.fx-mechanics.FxmeCompressor"
    FEATURES audio-effect compressor stereo)

# ── Pure Data external ────────────────────────────────────────────────────────
# Shares the DSP source (PluginProcessor + Compressor + VuMeter) with the VST3
# target; the only divergence is PdMain.cpp (Pd entry points) and the
# FXME_PD_BUILD compile flag, which neuters the editor in PluginProcessor.
include(${CMAKE_CURRENT_LIST_DIR}/../PdCommon/PdExternal.cmake)
fxme_add_pd_external(FxmeCompressor_pd
    LIBNAME   fxmecompressor~
    SOURCES
        PdMain.cpp
        PluginProcessor.cpp
        Compressor.cpp
    INCLUDES
        ${CMAKE_CURRENT_SOURCE_DIR}
        # ../VuMeter holds the re-export shim; FXMETOOLS_ROOT makes the
        # header-only <FxmeTools/dsp/VuMeter.h> resolve in the Pd build.
        ${CMAKE_CURRENT_SOURCE_DIR}/../VuMeter
        ${FXMETOOLS_ROOT}
    DEFINES
        JucePlugin_Name="FxmeCompressor"
)
