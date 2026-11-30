#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowGain", "Low Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowFreq", "Low Freq", juce::NormalisableRange<float>(20.0f, 500.0f, 1.0f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midGain", "Mid Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midFreq", "Mid Freq", juce::NormalisableRange<float>(500.0f, 5000.0f, 1.0f), 1152.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highGain", "High Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highFreq", "High Freq", juce::NormalisableRange<float>(5000.0f, 20000.0f, 1.0f), 7044.0f));
    
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowWidth", "Low Width", juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midWidth", "Mid Width", juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 121.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highWidth", "High Width", juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 130.0f));
    
    params.push_back(std::make_unique<juce::AudioParameterFloat>("tapeDrive", "Tape Drive", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 35.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("warmth", "Warmth", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 40.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("dryWet", "Dry/Wet", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    
    params.push_back(std::make_unique<juce::AudioParameterFloat>("threshold", "Threshold", juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -18.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ratio", "Ratio", juce::NormalisableRange<float>(1.0f, 20.0f, 0.01f), 4.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f), 30.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release", juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f), 250.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("makeup", "Makeup Gain", juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 3.0f));
    
    params.push_back(std::make_unique<juce::AudioParameterFloat>("inputGain", "Input Gain", juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 4.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("truePeak", "True Peak Ceiling", juce::NormalisableRange<float>(-1.0f, 0.0f, 0.1f), -0.3f));
    
    return { params.begin(), params.end() };
}

SynthRitualMasteringProcessor::SynthRitualMasteringProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
                     #if !JucePlugin_IsMidiEffect
                      #if !JucePlugin_IsSynth
                       .withInput("Input", juce::AudioChannelSet::stereo(), true)
                      #endif
                       .withOutput("Output", juce::AudioChannelSet::stereo(), true)
                     #endif
                       ),
#endif
    parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

SynthRitualMasteringProcessor::~SynthRitualMasteringProcessor()
{
}

bool SynthRitualMasteringProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
    return true;
}

void SynthRitualMasteringProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    processorChain.prepare({ sampleRate, (juce::uint32)samplesPerBlock, 2 });
}

void SynthRitualMasteringProcessor::releaseResources()
{
}

void SynthRitualMasteringProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());
    
    // Crear un AudioBlock a partir del buffer y luego el contexto
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    processorChain.process(context);
}

juce::AudioProcessorEditor* SynthRitualMasteringProcessor::createEditor()
{
    return new SynthRitualMasteringEditor(*this);
}

void SynthRitualMasteringProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void SynthRitualMasteringProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));
    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new SynthRitualMasteringProcessor();
}
