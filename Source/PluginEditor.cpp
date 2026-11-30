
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

    powerButton.setColour(
        juce::ToggleButton::textColourId,
        juce::Colour(220, 230, 235));
    powerButton.setColour(
        juce::ToggleButton::tickColourId,
        juce::Colour(255, 170, 55));
    addAndMakeVisible(powerButton);

    powerAttachment =
        std::make_unique<ButtonAttachment>(
            params, "POWER", powerButton);

    startTimerHz(30);
}

void MixRTubePreAudioProcessorEditor::setupSlider(
    juce::Slider& slider,
    juce::Label& label,
    const juce::String& name)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, false, 0, 0);

    slider.setColour(
        juce::Slider::rotarySliderFillColourId,
        juce::Colour(30, 210, 220));
    slider.setColour(
        juce::Slider::rotarySliderOutlineColourId,
        juce::Colour(65, 85, 100));
    slider.setColour(
        juce::Slider::thumbColourId,
        juce::Colour(245, 190, 90));

    addAndMakeVisible(slider);

    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setFont(juce::Font(13.0f, juce::Font::bold));
    label.setColour(
        juce::Label::textColourId,
        juce::Colour(190, 215, 220));

    addAndMakeVisible(label);
}

void MixRTubePreAudioProcessorEditor::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    juce::ColourGradient background(
        juce::Colour(13, 23, 35),
        0.0f, 0.0f,
        juce::Colour(4, 9, 16),
        900.0f, 620.0f,
        false);

    g.setGradientFill(background);
    g.fillAll();

    // Outer metal chassis
    g.setColour(juce::Colour(105, 125, 140));
    g.drawRoundedRectangle(
        bounds.reduced(8.0f), 12.0f, 2.0f);

    g.setColour(juce::Colour(25, 42, 55));
    g.fillRoundedRectangle(
        bounds.reduced(14.0f), 9.0f);

    // Header
    g.setColour(juce::Colour(100, 235, 235));
    g.setFont(juce::Font(30.0f, juce::Font::bold));
    g.drawText(
        "MIX-R TUBE PRE",
        30, 22, 500, 42,
        juce::Justification::centredLeft);

    g.setColour(juce::Colour(155, 180, 190));
    g.setFont(11.0f);
    g.drawText(
        "UNIVERSAL TUBE PREAMP SIMULATOR",
        33, 63, 400, 20,
        juce::Justification::centredLeft);

    // Display frame
    juce::Rectangle<float> display(35.0f, 105.0f, 830.0f, 190.0f);

    g.setColour(juce::Colour(115, 140, 150));
    g.fillRoundedRectangle(display, 8.0f);

    g.setColour(juce::Colour(5, 12, 21));
    g.fillRoundedRectangle(display.reduced(4.0f), 6.0f);

    auto screen = display.reduced(9.0f);

    juce::ColourGradient screenGradient(
        juce::Colour(5, 23, 35),
        screen.getX(), screen.getY(),
        juce::Colour(1, 7, 14),
        screen.getRight(), screen.getBottom(),
        false);

    g.setGradientFill(screenGradient);
    g.fillRoundedRectangle(screen, 5.0f);

    // Stereo VU meters
    const float meterX = 65.0f;
    const float meterWidth = 340.0f;
    const float meterHeight = 25.0f;

    auto drawMeter = [&] (float y, float level, const juce::String& name)
    {
        g.setColour(juce::Colour(70, 95, 105));
        g.drawRoundedRectangle(
            meterX, y, meterWidth, meterHeight, 4.0f, 1.0f);

        const float fillWidth = meterWidth * juce::jlimit(0.0f, 1.0f, level);

        juce::ColourGradient meterGradient(
            juce::Colour(20, 190, 165),
            meterX, y,
            juce::Colour(255, 175, 65),
            meterX + meterWidth, y,
            false);

        g.setGradientFill(meterGradient);

        if (fillWidth > 0.0f)
            g.fillRoundedRectangle(
                meterX + 2.0f, y + 2.0f,
                juce::jmax(0.0f, fillWidth - 4.0f),
                meterHeight - 4.0f, 3.0f);

        g.setColour(juce::Colour(170, 195, 200));
        g.setFont(10.0f);
        g.drawText(
            name, meterX, y - 15.0f, 80.0f, 13.0f,
            juce::Justification::left);
    };

    drawMeter(145.0f, leftDisplayLevel, "LEFT");
    drawMeter(205.0f, rightDisplayLevel, "RIGHT");

    // Tube windows
    const float tubeLevels[] = {
        leftDisplayLevel,
        rightDisplayLevel
    };

    for (int i = 0; i < 2; ++i)
    {
        const float x = 475.0f + i * 175.0f;
        const float level = tubeLevels[i];

        g.setColour(juce::Colour(85, 115, 130));
        g.fillRoundedRectangle(
            x, 120.0f, 125.0f, 145.0f, 10.0f);

        g.setColour(juce::Colour(8, 13, 20));
        g.fillRoundedRectangle(
            x + 5.0f, 125.0f, 115.0f, 135.0f, 8.0f);

        const float glow = juce::jmap(
            juce::jlimit(0.0f, 1.0f, level),
            0.0f, 1.0f, 0.08f, 0.85f);

        g.setColour(
            juce::Colour(255, 145, 45).withAlpha(glow));

        g.fillEllipse(
            x + 27.0f, 137.0f, 70.0f, 105.0f);

        g.setColour(
            juce::Colour(255, 190, 95).withAlpha(
                0.35f + glow * 0.65f));

        g.drawEllipse(
            x + 27.0f, 137.0f, 70.0f, 105.0f, 2.0f);

        g.setColour(
            juce::Colour(255, 215, 155).withAlpha(
                0.35f + glow * 0.65f));

        g.drawLine(
            x + 62.0f, 150.0f,
            x + 62.0f, 225.0f, 1.5f);
    }

    // Glass reflection
    g.setColour(juce::Colours::white.withAlpha(0.045f));

    juce::Path reflection;
    reflection.startNewSubPath(40.0f, 110.0f);
    reflection.lineTo(350.0f, 110.0f);
    reflection.lineTo(240.0f, 170.0f);
    reflection.lineTo(40.0f, 170.0f);
    reflection.closeSubPath();

    g.fillPath(reflection);

    // Lower panel separator
    g.setColour(juce::Colour(75, 115, 130));
    g.drawLine(30.0f, 325.0f, 870.0f, 325.0f, 1.0f);

    g.setColour(juce::Colour(110, 190, 200));
    g.setFont(11.0f);
    g.drawText(
        "ANALOG TUBE PROCESSING",
        35, 570, 400, 20,
        juce::Justification::left);

    g.setColour(juce::Colour(100, 120, 130));
    g.drawText(
        "MIX-R AUDIO",
        680, 570, 180, 20,
        juce::Justification::right);
}

void MixRTubePreAudioProcessorEditor::resized()
{
    inputSlider.setBounds(65, 350, 105, 105);
    driveSlider.setBounds(200, 350, 105, 105);
    lowCutSlider.setBounds(335, 350, 105, 105);
    airSlider.setBounds(470, 350, 105, 105);
    outputSlider.setBounds(605, 350, 105, 105);
    mixSlider.setBounds(740, 350, 105, 105);

    inputLabel.setBounds(65, 455, 105, 25);
    driveLabel.setBounds(200, 455, 105, 25);
    lowCutLabel.setBounds(335, 455, 105, 25);
    airLabel.setBounds(470, 455, 105, 25);
    outputLabel.setBounds(605, 455, 105, 25);
    mixLabel.setBounds(740, 455, 105, 25);

    characterLabel.setBounds(350, 510, 120, 22);
    characterBox.setBounds(350, 532, 120, 28);

    powerButton.setBounds(745, 35, 110, 30);
}

void MixRTubePreAudioProcessorEditor::timerCallback()
{
    // Read actual stereo signal levels from the audio processor.
    const float leftTarget = audioProcessor.leftLevel.load();
    const float rightTarget = audioProcessor.rightLevel.load();

    // Convert RMS signal into a useful visual meter range.
    const float leftVisual = juce::jlimit(
        0.0f, 1.0f, leftTarget * 3.5f);

    const float rightVisual = juce::jlimit(
        0.0f, 1.0f, rightTarget * 3.5f);

    // Smooth attack and release for natural movement.
    const float smoothing = 0.35f;

    leftDisplayLevel +=
        (leftVisual - leftDisplayLevel) * smoothing;

    rightDisplayLevel +=
        (rightVisual - rightDisplayLevel) * smoothing;

    repaint();
}
