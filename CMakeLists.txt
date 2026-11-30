cmake_minimum_required(VERSION 3.15)
project(SynthRitualMasteringSuite VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

# Desactivar VST2 completamente
set(JUCE_BUILD_VST2 OFF)

# Descargar JUCE automáticamente
include(FetchContent)
FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG 7.0.12
)
FetchContent_MakeAvailable(JUCE)

# Crear el plugin VST3 y AU
juce_add_plugin(SynthRitualMastering
    COMPANY_NAME "SYNTH RITUAL"
    PLUGIN_MANUFACTURER_CODE SyRi
    PLUGIN_CODE SRMS
    FORMATS VST3 AU
    PRODUCT_NAME "SYNTH RITUAL Mastering Suite"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD TRUE
)

# Archivos fuente
target_sources(SynthRitualMastering
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
)

# Enlaces necesarios
target_link_libraries(SynthRitualMastering
    PRIVATE
        juce::juce_audio_utils
        juce::juce_dsp
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)
