
#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

// Custom metallic knob design
class MixRMetalLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(
        juce::Graphics& g,
        int x, int y,
        int width, int height,
        float sliderPos,
        float rotaryStartAngle,
        float rotaryEndAngle,
        juce::Slider& slider) override
    {
        juce::ignoreUnused(slider);

        const float diameter =
            juce::jmin((float)width, (float)height) - 16.0f;

        const float radius = diameter * 0.5f;
        const float centreX = x + width * 0.5f;
        const float centreY = y + height * 0.5f;

        const float angle =
            rotaryStartAngle +
            sliderPos * (rotaryEndAngle - rotaryStartAngle);

        // Outer metallic shadow
        g.setColour(juce::Colours::black.withAlpha(0.55f));
        g.fillEllipse(
            centreX - radius - 2.0f,
            centreY - radius + 2.0f,
            diameter + 4.0f,
            diameter + 4.0f);

        // Brushed metal outer ring
        juce::ColourGradient metal(
            juce::Colour(225, 232, 235),
            centreX, centreY - radius,
            juce::Colour(65, 80, 92),
            centreX, centreY + radius,
            false);

        metal.addColour(0.25, juce::Colour(130, 150, 160));
        metal.addColour(0.50, juce::Colour(235, 240, 240));
        metal.addColour(0.75, juce::Colour(95, 110, 120));

        g.setGradientFill(metal);
        g.fillEllipse(
            centreX - radius,
            centreY - radius,
            diameter,
            diameter);

        // Inner dark metal face
        const float innerRadius = radius * 0.83f;

        juce::ColourGradient face(
            juce::Colour(75, 95, 108),
            centreX, centreY - innerRadius,
            juce::Colour(12, 22, 32),
            centreX, centreY + innerRadius,
            false);

        face.addColour(0.45, juce::Colour(45, 62, 75));

        g.setGradientFill(face);
        g.fillEllipse(
            centreX - innerRadius,
            centreY - innerRadius,
            innerRadius * 2.0f,
            innerRadius * 2.0f);

        // Inner metallic border
        g.setColour(juce::Colour(160, 185, 195).withAlpha(0.65f));
        g.drawEllipse(
            centreX - innerRadius,
            centreY - innerRadius,
            innerRadius * 2.0f,
            innerRadius * 2.0f,
            1.2f);

        // Rotary indicator track
        const float trackRadius = radius * 0.70f;

        juce::Path track;
        track.addCentredArc(
            centreX, centreY,
            trackRadius, trackRadius,
            0.0f,
            rotaryStartAngle,
            rotaryEndAngle,
            true);

        g.setColour(juce::Colour(90, 115, 125));
        g.strokePath(
            track,
            juce::PathStrokeType(3.0f));

        // Active turquoise arc
        juce::Path activeArc;
        activeArc.addCentredArc(
            centreX, centreY,
            trackRadius, trackRadius,
            0.0f,
            rotaryStartAngle,
            angle,
            true);

        g.setColour(juce::Colour(35, 220, 220));
        g.strokePath(
            activeArc,
            juce::PathStrokeType(
                3.5f,
                juce::PathStrokeType::curved,
                juce::PathStrokeType::rounded));

        // Centre hub
        const float hubRadius = radius * 0.35f;

        juce::ColourGradient hub(
            juce::Colour(145, 160, 170),
            centreX, centreY - hubRadius,
            juce::Colour(25, 38, 50),
            centreX, centreY + hubRadius,
            false);

        g.setGradientFill(hub);
        g.fillEllipse(
            centreX - hubRadius,
            centreY - hubRadius,
            hubRadius * 2.0f,
            hubRadius * 2.0f);

        // Indicator pointer
        const float pointerLength = radius * 0.66f;
        const float pointerWidth = 4.0f;

        juce::Point<float> pointerEnd(
            centreX + std::sin(angle) * pointerLength,
            centreY - std::cos(angle) * pointerLength);

        g.setColour(juce::Colour(255, 190, 80));
        g.drawLine(
            centreX, centreY,
            pointerEnd.x, pointerEnd.y,
            pointerWidth);

        g.setColour(juce::Colour(255, 225, 160));
        g.fillEllipse(
            pointerEnd.x - 2.0f,
            pointerEnd.y - 2.0f,
            4.0f, 4.0f);

        // Centre screw detail
        g.setColour(juce::Colour(185, 200, 205));
        g.fillEllipse(
            centreX - 3.0f,
            centreY - 3.0f,
            6.0f, 6.0f);
    }
};

class MixRTubePreAudioProcessorEditor : public juce::AudioProcessorEditor,
                                        private juce::Timer
{
public:
    explicit MixRTubePreAudioProcessorEditor(
        MixRTubePreAudioProcessor&);

    ~MixRTubePreAudioProcessorEditor() override = default;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    void setupSlider(
        juce::Slider&,
        juce::Label&,
        const juce::String&);

    MixRMetalLookAndFeel metalLookAndFeel;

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

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(
        MixRTubePreAudioProcessorEditor)
};
