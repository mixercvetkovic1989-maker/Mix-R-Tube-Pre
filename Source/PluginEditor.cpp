#include "PluginProcessor.h"
#include "PluginEditor.h"

MixRTubePreAudioProcessorEditor::MixRTubePreAudioProcessorEditor(
    MixRTubePreAudioProcessor& p)
    : juce::AudioProcessorEditor(&p), audioProcessor(p)
{
    setSize(900, 620);

    auto& params = audioProcessor.parameters;

    setupSlider(inputSlider, inputLabel, "INPUT");
    setupSlider(driveSlider, driveLabel, "TUBE DRIVE");
    setupSlider(lowCutSlider, lowCutLabel, "LOW CUT");
    setupSlider(airSlider, airLabel, "AIR");
    setupSlider(outputSlider, outputLabel, "OUTPUT");
    setupSlider(mixSlider, mixLabel, "MIX");

    inputAttachment = std::make_unique<SliderAttachment>(params, "INPUT", inputSlider);
    driveAttachment = std::make_unique<SliderAttachment>(params, "DRIVE", driveSlider);
    lowCutAttachment = std::make_unique<SliderAttachment>(params, "LOWCUT", lowCutSlider);
    airAttachment = std::make_unique<SliderAttachment>(params, "AIR", airSlider);
    outputAttachment = std::make_unique<SliderAttachment>(params, "OUTPUT", outputSlider);
    mixAttachment = std::make_unique<SliderAttachment>(params, "MIX", mixSlider);

    characterBox.addItem("VINTAGE", 1);
    characterBox.addItem("MODERN", 2);
    characterBox.setColour(juce::ComboBox::backgroundColourId, juce::Colour(18, 29, 42));
    characterBox.setColour(juce::ComboBox::textColourId, juce::Colour(100, 230, 235));
    characterBox.setColour(juce::ComboBox::outlineColourId, juce::Colour(100, 150, 165));
    addAndMakeVisible(characterBox);

    characterLabel.setText("CHARACTER", juce::dontSendNotification);
    characterLabel.setJustificationType(juce::Justification::centred);
    characterLabel.setColour(juce::Label::textColourId, juce::Colour(160, 190, 200));
    characterLabel.setFont(juce::Font(juce::FontOptions(12.0f).withStyle("Bold")));
    addAndMakeVisible(characterLabel);

    characterAttachment = std::make_unique<ComboAttachment>(params, "CHARACTER", characterBox);

    powerButton.setClickingTogglesState(true);
    powerButton.setColour(juce::TextButton::buttonColourId, juce::Colour(25, 35, 45));
    powerButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(255, 190, 35));
    powerButton.setColour(juce::TextButton::textColourOffId, juce::Colours::white);
    powerButton.setColour(juce::TextButton::textColourOnId, juce::Colour(25, 25, 20));
    powerButton.setColour(juce::TextButton::outlineColourId, juce::Colour(130, 155, 165));
    powerButton.setButtonText("POWER");
    powerButton.setTooltip("Switch audio processing on or off");
    addAndMakeVisible(powerButton);

    powerAttachment = std::make_unique<ButtonAttachment>(params, "POWER", powerButton);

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
    slider.setRotaryParameters(juce::MathConstants<float>::pi * 1.25f,
                               juce::MathConstants<float>::pi * 2.75f, true);
    addAndMakeVisible(slider);

    label.setText(name, juce::dontSendNotification);
    label.setJustificationType(juce::Justification::centred);
    label.setColour(juce::Label::textColourId, juce::Colour(185, 205, 212));
    label.setFont(juce::Font(juce::FontOptions(12.0f).withStyle("Bold")));
    addAndMakeVisible(label);
}

void MixRTubePreAudioProcessorEditor::paint(juce::Graphics& g)
{
    const auto bounds = getLocalBounds().toFloat();

    // Deep blue metal chassis
    juce::ColourGradient background(juce::Colour(34, 52, 68), 0.0f, 0.0f,
                                     juce::Colour(7, 15, 25), 0.0f, (float)getHeight(), false);
    background.addColour(0.48, juce::Colour(17, 31, 45));
    g.setGradientFill(background);
    g.fillAll();

    g.setColour(juce::Colour(120, 155, 170).withAlpha(0.65f));
    g.drawRoundedRectangle(bounds.reduced(8.0f), 12.0f, 2.0f);
    g.setColour(juce::Colours::black.withAlpha(0.55f));
    g.drawRoundedRectangle(bounds.reduced(13.0f), 9.0f, 1.0f);

    // Header plate
    auto header = juce::Rectangle<float>(24.0f, 18.0f, 852.0f, 62.0f);
    g.setColour(juce::Colour(5, 13, 22).withAlpha(0.72f));
    g.fillRoundedRectangle(header, 7.0f);
    g.setColour(juce::Colour(100, 145, 160).withAlpha(0.7f));
    g.drawRoundedRectangle(header, 7.0f, 1.0f);

    g.setColour(juce::Colour(225, 235, 238));
    g.setFont(juce::Font(juce::FontOptions(25.0f).withStyle("Bold")));
    g.drawText("MIX-R TUBE PRE", 42, 25, 360, 30, juce::Justification::centredLeft);

    g.setColour(juce::Colour(90, 220, 225));
    g.setFont(juce::Font(juce::FontOptions(10.5f).withStyle("Bold")));
    g.drawText("UNIVERSAL TUBE PREAMP SIMULATOR", 44, 55, 360, 14,
               juce::Justification::centredLeft);

    g.setColour(juce::Colour(150, 175, 185));
    g.setFont(juce::Font(juce::FontOptions(10.0f)));
    g.drawText("MIX-R AUDIO", 690, 42, 150, 18, juce::Justification::centredRight);

    // Meter and tube display panel
    auto display = juce::Rectangle<float>(32.0f, 96.0f, 836.0f, 205.0f);
    g.setColour(juce::Colour(3, 9, 15));
    g.fillRoundedRectangle(display, 9.0f);
    g.setColour(juce::Colour(85, 125, 145));
    g.drawRoundedRectangle(display, 9.0f, 1.4f);

    g.setColour(juce::Colour(115, 155, 170));
    g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
    g.drawText("STEREO LEVEL", 52, 108, 180, 16, juce::Justification::centredLeft);

    const float left = juce::jlimit(0.0f, 1.0f, leftDisplayLevel * 3.2f);
    const float right = juce::jlimit(0.0f, 1.0f, rightDisplayLevel * 3.2f);

    auto drawMeter = [&g](float x, float y, float level, const juce::String& channel)
    {
        g.setColour(juce::Colour(145, 170, 180));
        g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
        g.drawText(channel, (int)x, (int)y - 15, 30, 12, juce::Justification::centredLeft);

        const auto meter = juce::Rectangle<float>(x, y, 300.0f, 15.0f);
        g.setColour(juce::Colour(18, 30, 38));
        g.fillRoundedRectangle(meter, 3.0f);

        const float width = meter.getWidth() * level;
        juce::ColourGradient glow(juce::Colour(45, 220, 185), x, y,
                                  juce::Colour(255, 175, 55), x + 300.0f, y, false);
        g.setGradientFill(glow);
        g.fillRoundedRectangle(juce::Rectangle<float>(x, y, width, 15.0f), 3.0f);

        g.setColour(juce::Colour(160, 190, 195).withAlpha(0.35f));
        g.drawRoundedRectangle(meter, 3.0f, 1.0f);
    };

    drawMeter(54.0f, 145.0f, left, "L");
    drawMeter(54.0f, 188.0f, right, "R");

    // Two stylised glowing tubes
    auto drawTube = [&g](float cx, float cy, float level, const juce::String& label)
    {
        const float glowAlpha = 0.12f + level * 0.42f;

        g.setColour(juce::Colour(255, 150, 45).withAlpha(glowAlpha * 0.22f));
        g.fillEllipse(cx - 43.0f, cy - 54.0f, 86.0f, 108.0f);

        juce::ColourGradient glass(juce::Colour(115, 160, 170).withAlpha(0.45f),
                                   cx - 18.0f, cy - 42.0f,
                                   juce::Colour(12, 22, 30).withAlpha(0.95f),
                                   cx + 18.0f, cy + 45.0f, false);
        glass.addColour(0.48, juce::Colour(35, 55, 62).withAlpha(0.9f));
        g.setGradientFill(glass);
        g.fillRoundedRectangle(cx - 25.0f, cy - 48.0f, 50.0f, 96.0f, 15.0f);

        g.setColour(juce::Colour(170, 195, 200).withAlpha(0.8f));
        g.drawRoundedRectangle(cx - 25.0f, cy - 48.0f, 50.0f, 96.0f, 15.0f, 1.2f);

        g.setColour(juce::Colour(255, 170, 65).withAlpha(glowAlpha));
        g.fillRoundedRectangle(cx - 7.0f, cy - 28.0f, 14.0f, 56.0f, 6.0f);

        g.setColour(juce::Colour(255, 220, 145).withAlpha(0.55f + level * 0.4f));
        g.drawLine(cx, cy - 25.0f, cx, cy + 25.0f, 2.0f);
        g.drawLine(cx - 12.0f, cy - 12.0f, cx + 12.0f, cy - 12.0f, 1.2f);
        g.drawLine(cx - 12.0f, cy + 12.0f, cx + 12.0f, cy + 12.0f, 1.2f);

        g.setColour(juce::Colour(170, 195, 205));
        g.setFont(juce::Font(juce::FontOptions(9.0f).withStyle("Bold")));
        g.drawText(label, (int)cx - 35, (int)cy + 55, 70, 13, juce::Justification::centred);
    };

    drawTube(480.0f, 185.0f, left, "LEFT");
    drawTube(585.0f, 185.0f, right, "RIGHT");

    // Display glass reflection
    juce::Path reflection;
    reflection.startNewSubPath(350.0f, 105.0f);
    reflection.lineTo(520.0f, 105.0f);
    reflection.lineTo(445.0f, 292.0f);
    reflection.lineTo(375.0f, 292.0f);
    reflection.closeSubPath();
    g.setColour(juce::Colours::white.withAlpha(0.025f));
    g.fillPath(reflection);

    // Lower control deck
    auto controlDeck = juce::Rectangle<float>(32.0f, 316.0f, 836.0f, 274.0f);
    g.setColour(juce::Colour(10, 21, 32).withAlpha(0.78f));
    g.fillRoundedRectangle(controlDeck, 9.0f);
    g.setColour(juce::Colour(85, 125, 145).withAlpha(0.8f));
    g.drawRoundedRectangle(controlDeck, 9.0f, 1.2f);

    g.setColour(juce::Colour(105, 150, 165));
    g.setFont(juce::Font(juce::FontOptions(10.0f).withStyle("Bold")));
    g.drawText("TONE & LEVEL CONTROLS", 52, 326, 250, 15,
               juce::Justification::centredLeft);

    // Small decorative screw heads
    for (auto point : { juce::Point<float>(42.0f, 106.0f), juce::Point<float>(858.0f, 106.0f),
                        juce::Point<float>(42.0f, 580.0f), juce::Point<float>(858.0f, 580.0f) })
    {
        g.setColour(juce::Colour(125, 150, 160));
        g.fillEllipse(point.x - 3.0f, point.y - 3.0f, 6.0f, 6.0f);
        g.setColour(juce::Colour(25, 40, 50));
        g.drawLine(point.x - 2.0f, point.y, point.x + 2.0f, point.y, 1.0f);
    }
}

void MixRTubePreAudioProcessorEditor::resized()
{
    // Six rotary controls, evenly spaced
    const int knobY = 365;
    const int knobSize = 86;
    const int labelY = 458;
    const int labelHeight = 22;
    const int startX = 52;
    const int spacing = 126;

    juce::Slider* sliders[] = {
        &inputSlider, &driveSlider, &lowCutSlider,
        &airSlider, &outputSlider, &mixSlider
    };

    juce::Label* labels[] = {
        &inputLabel, &driveLabel, &lowCutLabel,
        &airLabel, &outputLabel, &mixLabel
    };

    for (int i = 0; i < 6; ++i)
    {
        const int x = startX + i * spacing;
        sliders[i]->setBounds(x, knobY, knobSize, knobSize);
        labels[i]->setBounds(x - 8, labelY, knobSize + 16, labelHeight);
    }

    characterLabel.setBounds(250, 510, 150, 20);
    characterBox.setBounds(260, 535, 130, 28);

    powerButton.setBounds(690, 520, 145, 42);
}

void MixRTubePreAudioProcessorEditor::timerCallback()
{
    const float targetLeft = audioProcessor.leftLevel.load();
    const float targetRight = audioProcessor.rightLevel.load();

    leftDisplayLevel = juce::jmax(targetLeft, leftDisplayLevel * 0.82f);
    rightDisplayLevel = juce::jmax(targetRight, rightDisplayLevel * 0.82f);

    repaint();
}
