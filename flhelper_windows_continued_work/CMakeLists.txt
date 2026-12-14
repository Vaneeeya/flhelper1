cmake_minimum_required(VERSION 3.22)
project(flhelper VERSION 0.1.0)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use JUCE source checkout when JUCE_SOURCE_DIR is supplied,
# otherwise use an installed JUCE CMake package.
if (DEFINED JUCE_SOURCE_DIR AND EXISTS "${JUCE_SOURCE_DIR}/CMakeLists.txt")
    add_subdirectory("${JUCE_SOURCE_DIR}" JUCE)
else()
    find_package(JUCE CONFIG REQUIRED)
endif()

juce_add_plugin(flhelper
    COMPANY_NAME "flhelper"
    BUNDLE_ID "com.flhelper.ai-mixing-engine"
    PLUGIN_MANUFACTURER_CODE Flhp
    PLUGIN_CODE Flh1
    FORMATS VST3
    PRODUCT_NAME "flhelper"
    DESCRIPTION "flhelper - AI Mixing Engine"
    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS FALSE
    COPY_PLUGIN_AFTER_BUILD FALSE
)

target_sources(flhelper PRIVATE
    Source/PluginProcessor.cpp
    Source/PluginEditor.cpp
)

target_compile_definitions(flhelper PUBLIC
    JUCE_WEB_BROWSER=0
    JUCE_USE_CURL=0
    JUCE_VST3_CAN_REPLACE_VST2=0
)

target_link_libraries(flhelper PRIVATE
    juce::juce_audio_utils
    juce::juce_dsp
    juce::juce_recommended_config_flags
    juce::juce_recommended_lto_flags
    juce::juce_recommended_warning_flags
)
