cmake_minimum_required(VERSION 3.22)
project(MidiOuija VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

option(MIDIOUIJA_INSTALL_LOCAL "Copy plugin to local VST3 directories after build" ON)

FetchContent_Declare(
    JUCE
    GIT_REPOSITORY https://github.com/juce-framework/JUCE.git
    GIT_TAG        7.0.9
    GIT_SHALLOW    TRUE
    GIT_PROGRESS   TRUE
)
FetchContent_MakeAvailable(JUCE)

juce_add_plugin(MidiOuija
    VERSION                   1.0.0
    COMPANY_NAME              "GaresonC"
    IS_SYNTH                  TRUE
    NEEDS_MIDI_INPUT          FALSE
    NEEDS_MIDI_OUTPUT         TRUE
    IS_MIDI_EFFECT            FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD   ${MIDIOUIJA_INSTALL_LOCAL}
    VST3_COPY_DIR             "C:/Program Files/Steinberg/VstPlugins"
    PLUGIN_MANUFACTURER_CODE  Grsc
    PLUGIN_CODE               MdOj
    FORMATS                   VST3 Standalone
    PRODUCT_NAME              "Midi Ouija"
)

juce_generate_juce_header(MidiOuija)

target_sources(MidiOuija
    PRIVATE
        Source/PluginProcessor.cpp
        Source/PluginEditor.cpp
        Source/DetailView.cpp
        Source/SimpleView.cpp
        Source/StepDotGrid.cpp
        Source/Modules/LFOModule.cpp
        Source/Modules/StepSequencer.cpp
        Source/Modules/SampleAndHold.cpp
        Source/Modules/Quantizer.cpp
        Source/Modules/EnvelopeGenerator.cpp
)

target_compile_definitions(MidiOuija
    PUBLIC
        JUCE_WEB_BROWSER=0
        JUCE_USE_CURL=0
        JUCE_VST3_CAN_REPLACE_VST2=0
        JUCE_DISPLAY_SPLASH_SCREEN=0
        JUCE_MODAL_LOOPS_PERMITTED=1
)

target_link_libraries(MidiOuija
    PRIVATE
        juce::juce_audio_utils
    PUBLIC
        juce::juce_recommended_config_flags
        juce::juce_recommended_lto_flags
        juce::juce_recommended_warning_flags
)

if(MIDIOUIJA_INSTALL_LOCAL)
    add_custom_command(TARGET MidiOuija_VST3 POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_CURRENT_BINARY_DIR}/MidiOuija_artefacts/$<CONFIG>/VST3/Midi Ouija.vst3"
            "C:/Program Files/Common Files/VST3/Midi Ouija.vst3"
        COMMENT "Installing VST3 to Common Files/VST3..."
    )
endif()
