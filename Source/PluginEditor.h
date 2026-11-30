
#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

class MixRTubePreAudioProcessorEditor : public juce::AudioProcessorEditor,
                                        private juce::Timer
{
public:
    explicit MixRTubePreAudioProcessorEditor (MixRTubePreAudioProcessor&);
    ~MixRTubePreAudioProcessorEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void setupSlider (juce::Slider&, juce::Label&, const juce::String&);

    MixRTubePreAudioProcessor& audioProcessor;

    juce::Slider inputSlider;
    juce::Slider driveSlider;
    juce::Slider lowCutSlider;
    juce::Slider airSlider;
    juce::Slider outputSlider;
    juce::Slider mixSlider;

    juce::Label inputLabel;
    juce::Label driveLabel;
    juce::Label lowCutLabel;
    juce::Label airLabel;
    juce::Label outputLabel;
    juce::Label mixLabel;

    juce::ComboBox characterBox;
    juce::Label characterLabel;

    juce::ToggleButton powerButton { "POWER" };

    using SliderAttachment =
        juce::AudioProcessorValueTreeState::SliderAttachment;

    using ComboAttachment =
        juce::AudioProcessorValueTreeState::ComboBoxAttachment;

    using ButtonAttachment =
        juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<SliderAttachment> inputAttachment;
    std::unique_ptr<SliderAttachment> driveAttachment;
    std::unique_ptr<SliderAttachment> lowCutAttachment;
    std::unique_ptr<SliderAttachment> airAttachment;
    std::unique_ptr<SliderAttachment> outputAttachment;
    std::unique_ptr<SliderAttachment> mixAttachment;

    std::unique_ptr<ComboAttachment> characterAttachment;
    std::unique_ptr<ButtonAttachment> powerAttachment;

    float leftDisplayLevel = 0.0f;
    float rightDisplayLevel = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (
        MixRTubePreAudioProcessorEditor)
};
