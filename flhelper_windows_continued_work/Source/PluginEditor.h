#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class FlhelperAudioProcessorEditor : public juce::AudioProcessorEditor
{
public:
    explicit FlhelperAudioProcessorEditor (FlhelperAudioProcessor&);
    ~FlhelperAudioProcessorEditor() override = default;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    FlhelperAudioProcessor& processor;
    juce::Slider inputSlider, outputSlider;
    juce::Label inputLabel, outputLabel, titleLabel, subtitleLabel;
    juce::TextButton bypassButton { "BYPASS" };
    using SliderAttachment = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ButtonAttachment = juce::AudioProcessorValueTreeState::ButtonAttachment;
    std::unique_ptr<SliderAttachment> inputAttachment, outputAttachment;
    std::unique_ptr<ButtonAttachment> bypassAttachment;
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (FlhelperAudioProcessorEditor)
};
