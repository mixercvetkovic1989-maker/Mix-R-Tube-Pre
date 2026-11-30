
#include "PluginProcessor.h"
#include "PluginEditor.h"

MixRTubePreAudioProcessorEditor::MixRTubePreAudioProcessorEditor(
    MixRTubePreAudioProcessor& p)
    : AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(900, 620);

    auto& params = audioProcessor.parameters;

    setupSlider(inputSlider, inputLabel, "INPUT");
    setupSlider(driveSlider, driveLabel, "TUBE DRIVE");
    setupSlider(lowCutSlider, lowCutLabel, "LOW CUT");
    setupSlider(airSlider, airLabel, "AIR");
    setupSlider(outputSlider, outputLabel, "OUTPUT");
    setupSlider(mixSlider, mixLabel, "MIX");

    inputAttachment = std::make_unique<SliderAttachment>(
        params, "INPUT", inputSlider);
    driveAttachment = std::make_unique<SliderAttachment>(
        params, "DRIVE", driveSlider);
    lowCutAttachment = std::make_unique<SliderAttachment>(
        params, "LOWCUT", lowCutSlider);
    airAttachment = std::make_unique<SliderAttachment>(
        params, "AIR", airSlider);
    outputAttachment = std::make_unique<SliderAttachment>(
        params, "OUTPUT", outputSlider);
    mixAttachment = std::make_unique<SliderAttachment>(
        params, "MIX", mixSlider);

    characterBox.addItem("VINTAGE", 1);
    characterBox.addItem("MODERN", 2);
    characterBox.setColour(
        juce::ComboBox::backgroundColourId,
        juce::Colour(18, 29, 42));
    characterBox.setColour(
        juce::ComboBox::textColourId,
        juce::Colour(100, 230, 235));
    addAndMakeVisible(characterBox);

    characterLabel.setText(
        "CHARACTER", juce::dontSendNotification);
    characterLabel.setJustificationType(
        juce::Justification::centred);
    characterLabel.setColour(
        juce::Label::textColourId,
        juce::Colour(160, 190, 200));
    addAndMakeVisible(characterLabel);

    characterAttachment =
        std::make_unique<ComboAttachment>(
            params, "CHARACTER", characterBox);

    powerButton.setClickingTogglesState(true);
    powerButton.setColour(
        juce::TextButton::buttonColourId,
        juce::Colour(25, 35, 45));
    powerButton.setColour(
        juce::TextButton::buttonOnColourId,
        juce::Colour(255, 190, 35));
    powerButton.setColour(
        juce::TextButton::textColourOffId,
        juce::Colours::white);
    powerButton.setColour(
        juce::TextButton::textColourOnId,
        juce::Colours::white);
    addAndMakeVisible(powerButton);

    powerAttachment =
        std::make_unique<ButtonAttachment>(
            params, "POWER", powerButton);

    startTimerHz(30);
}

MixRTubePreAudioProcessorEditor::~MixRTubePreAudioProcessorEditor()
{
    inputSlider.setLookAndFeel(nullptr);
    driveSlider.setLookAndFeel(nullptr);
    lowCutSlider.setLookAndFeel(nullptr);
    airSlider.setLookAndFeel(nullptr);
    outputSlider.setLookAndFeel(nullptr);
    mixSlider.setLookAndFeel(nullptr);
}

void MixRTubePreAudioProcessorEditor::setupSlider(
    juce::Slider& slider,
    juce::Label& label,
    const juce::String& name)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);
    slider.setLookAndFeel(&metalLookAndFeel);
    slider.setColour(
