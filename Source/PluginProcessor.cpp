
#include "PluginProcessor.h"
#include "PluginEditor.h"

MixRTubePreAudioProcessor::MixRTubePreAudioProcessor()
    : AudioProcessor (BusesProperties()
        .withInput  ("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      parameters (*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

MixRTubePreAudioProcessor::~MixRTubePreAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout
MixRTubePreAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "INPUT", "Input", juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));

    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "DRIVE", "Tube Drive", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 25.0f));

    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "LOWCUT", "Low Cut", juce::NormalisableRange<float>(20.0f, 500.0f, 1.0f), 30.0f));

    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "AIR", "Air", juce::NormalisableRange<float>(0.0f, 12.0f, 0.1f), 0.0f));

    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "OUTPUT", "Output", juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f), 0.0f));

    layout.add (std::make_unique<juce::AudioParameterFloat>(
        "MIX", "Mix", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));

    layout.add (std::make_unique<juce::AudioParameterChoice>(
        "CHARACTER", "Character",
        juce::StringArray { "Vintage", "Modern" }, 0));

    layout.add (std::make_unique<juce::AudioParameterBool>(
        "POWER", "Power", true));

    return layout;
}

void MixRTubePreAudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32> (samplesPerBlock);
    spec.numChannels = 1;

    lowCutLeft.reset();
    lowCutRight.reset();
    airLeft.reset();
    airRight.reset();

    lowCutLeft.prepare (spec);
    lowCutRight.prepare (spec);
    airLeft.prepare (spec);
    airRight.prepare (spec);

    leftLevel.store (0.0f);
    rightLevel.store (0.0f);
}

void MixRTubePreAudioProcessor::releaseResources() {}

bool MixRTubePreAudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainInputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void MixRTubePreAudioProcessor::processBlock (
    juce::AudioBuffer<float>& buffer,
    juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    juce::ignoreUnused (midiMessages);

    const int numSamples = buffer.getNumSamples();
    const int numChannels = buffer.getNumChannels();

    if (parameters.getRawParameterValue("POWER")->load() < 0.5f)
    {
        if (numChannels > 0)
            leftLevel.store (buffer.getRMSLevel (0, 0, numSamples));

        if (numChannels > 1)
            rightLevel.store (buffer.getRMSLevel (1, 0, numSamples));

        return;
    }

    const float input = juce::Decibels::decibelsToGain(
        parameters.getRawParameterValue("INPUT")->load());

    const float drive = parameters.getRawParameterValue("DRIVE")->load() / 100.0f;
    const float lowCut = parameters.getRawParameterValue("LOWCUT")->load();
    const float air = parameters.getRawParameterValue("AIR")->load();

    const float output = juce::Decibels::decibelsToGain(
        parameters.getRawParameterValue("OUTPUT")->load());

    const float mix = parameters.getRawParameterValue("MIX")->load() / 100.0f;

    const int character = static_cast<int>(
        parameters.getRawParameterValue("CHARACTER")->load());

    auto lowCutCoefficients =
        juce::dsp::IIR::Coefficients<float>::makeHighPass(
            getSampleRate(), lowCut);

    lowCutLeft.coefficients = lowCutCoefficients;
    lowCutRight.coefficients = lowCutCoefficients;

    auto airCoefficients =
        juce::dsp::IIR::Coefficients<float>::makeHighShelf(
            getSampleRate(), 8000.0, 0.707,
            juce::Decibels::decibelsToGain (air));

    airLeft.coefficients = airCoefficients;
    airRight.coefficients = airCoefficients;

    for (int channel = 0; channel < numChannels; ++channel)
    {
        auto* samples = buffer.getWritePointer(channel);

        auto& lowFilter = channel == 0 ? lowCutLeft : lowCutRight;
        auto& airFilter = channel == 0 ? airLeft : airRight;

        for (int i = 0; i < numSamples; ++i)
        {
            const float dry = samples[i];

            float processed = dry * input;
            processed = lowFilter.processSample (processed);

            const float driveAmount =
                1.0f + drive * (character == 0 ? 8.0f : 14.0f);

            processed = std::tanh (processed * driveAmount);

            processed = airFilter.processSample (processed);
            processed *= output;

            samples[i] = dry * (1.0f - mix) + processed * mix;
        }
    }

    // Measure the real stereo output signal for the VU meters and tube lights.
    if (numChannels > 0)
        leftLevel.store (buffer.getRMSLevel (0, 0, numSamples));

    if (numChannels > 1)
        rightLevel.store (buffer.getRMSLevel (1, 0, numSamples));
}

juce::AudioProcessorEditor* MixRTubePreAudioProcessor::createEditor()
{
    return new MixRTubePreAudioProcessorEditor (*this);
}

bool MixRTubePreAudioProcessor::hasEditor() const { return true; }

const juce::String MixRTubePreAudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MixRTubePreAudioProcessor::acceptsMidi() const { return false; }
bool MixRTubePreAudioProcessor::producesMidi() const { return false; }
bool MixRTubePreAudioProcessor::isMidiEffect() const { return false; }

double MixRTubePreAudioProcessor::getTailLengthSeconds() const { return 0.0; }

int MixRTubePreAudioProcessor::getNumPrograms() { return 1; }
int MixRTubePreAudioProcessor::getCurrentProgram() { return 0; }

void MixRTubePreAudioProcessor::setCurrentProgram (int index)
{
    juce::ignoreUnused (index);
}

const juce::String MixRTubePreAudioProcessor::getProgramName (int index)
{
    juce::ignoreUnused (index);
    return {};
}

void MixRTubePreAudioProcessor::changeProgramName (
    int index, const juce::String& newName)
{
    juce::ignoreUnused (index, newName);
}

void MixRTubePreAudioProcessor::getStateInformation (
    juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void MixRTubePreAudioProcessor::setStateInformation (
    const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (
        getXmlFromBinary (data, sizeInBytes));

    if (xml != nullptr && xml->hasTagName (parameters.state.getType()))
        parameters.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MixRTubePreAudioProcessor();
}
