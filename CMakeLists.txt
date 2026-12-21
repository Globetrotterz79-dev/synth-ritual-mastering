cmake_minimum_required(VERSION 3.15)

# Esta es la corrección mágica para que funcione en Macs más antiguos
if(APPLE)
    set(CMAKE_OSX_DEPLOYMENT_TARGET "10.15" CACHE STRING "Minimum macOS version")
endif()

project(SynthRitualMasteringSuite VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 8.0.6
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(SynthRitualMastering
    COMPANY_NAME "SYNTHRITUAL"
    PLUGIN_MANUFACTURER_CODE SyRi
    PLUGIN_CODE SRMS
    FORMATS VST3 AU
    PRODUCT_NAME "SynthRitual"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
    BUNDLE_ID "com.synthritual.mastering"
)

target_sources(SynthRitualMastering
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/CustomLookAndFeel.cpp
        Source/EqModule.cpp
        Source/SpectrumAnalyzerModule.cpp
        Source/SpectrumAnalyzerComponent.cpp
)

target_link_libraries(SynthRitualMastering
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_warning_flags
)
