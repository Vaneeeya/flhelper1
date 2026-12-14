#include "PluginEditor.h"

FlhelperAudioProcessorEditor::FlhelperAudioProcessorEditor (FlhelperAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (520, 330);

    auto setupSlider = [] (juce::Slider& s)
    {
        s.setSliderStyle (juce::Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle (juce::Slider::TextBoxBelow, false, 90, 24);
        s.setRange (-24.0, 24.0, 0.01);
        s.setTextValueSuffix (" dB");
        s.setColour (juce::Slider::rotarySliderFillColourId, juce::Colour (0xffff7626));
        s.setColour (juce::Slider::thumbColourId, juce::Colours::white);
        s.setColour (juce::Slider::textBoxTextColourId, juce::Colours::white);
        s.setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff202020));
        s.setColour (juce::Slider::textBoxOutlineColourId, juce::Colour (0xff444444));
    };
    setupSlider (inputSlider);
    setupSlider (outputSlider);

    addAndMakeVisible (inputSlider);
    addAndMakeVisible (outputSlider);
    addAndMakeVisible (bypassButton);

    titleLabel.setText ("flhelper", juce::dontSendNotification);
    titleLabel.setFont (juce::Font (juce::FontOptions (30.0f, juce::Font::bold)));
    titleLabel.setColour (juce::Label::textColourId, juce::Colours::white);
    addAndMakeVisible (titleLabel);

    subtitleLabel.setText ("AI MIXING ENGINE  •  V1.0 FOUNDATION", juce::dontSendNotification);
    subtitleLabel.setFont (juce::Font (juce::FontOptions (11.0f, juce::Font::bold)));
    subtitleLabel.setColour (juce::Label::textColourId, juce::Colour (0xffff7626));
    addAndMakeVisible (subtitleLabel);

    inputLabel.setText ("INPUT GAIN", juce::dontSendNotification);
    outputLabel.setText ("OUTPUT GAIN", juce::dontSendNotification);
    for (auto* l : { &inputLabel, &outputLabel })
    {
        l->setJustificationType (juce::Justification::centred);
        l->setColour (juce::Label::textColourId, juce::Colour (0xffcccccc));
        addAndMakeVisible (*l);
    }

    inputAttachment  = std::make_unique<SliderAttachment> (processor.parameters, "inputGain", inputSlider);
    outputAttachment = std::make_unique<SliderAttachment> (processor.parameters, "outputGain", outputSlider);
    bypassAttachment = std::make_unique<ButtonAttachment> (processor.parameters, "bypass", bypassButton);
    bypassButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xff292929));
    bypassButton.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xffff7626));
    bypassButton.setColour (juce::TextButton::textColourOffId, juce::Colours::white);
    bypassButton.setColour (juce::TextButton::textColourOnId, juce::Colours::white);
}

void FlhelperAudioProcessorEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff101010));
    g.setColour (juce::Colour (0xffff7626));
    g.fillRect (0, 0, getWidth(), 5);
    g.setColour (juce::Colour (0xff252525));
    g.drawRoundedRectangle (18.0f, 18.0f, (float) getWidth() - 36.0f, (float) getHeight() - 36.0f, 12.0f, 1.0f);
}

void FlhelperAudioProcessorEditor::resized()
{
    titleLabel.setBounds (32, 25, 240, 40);
    subtitleLabel.setBounds (34, 66, 300, 20);
    inputLabel.setBounds (65, 105, 150, 24);
    outputLabel.setBounds (305, 105, 150, 24);
    inputSlider.setBounds (45, 125, 190, 150);
    outputSlider.setBounds (285, 125, 190, 150);
    bypassButton.setBounds (185, 285, 150, 28);
}
