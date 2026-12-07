#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // EQ - Todo en 0 dB o frecuencias estándar
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowGain", "Low Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowFreq", "Low Freq", juce::NormalisableRange<float>(20.0f, 500.0f, 1.0f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midGain", "Mid Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midFreq", "Mid Freq", juce::NormalisableRange<float>(500.0f, 5000.0f, 1.0f), 1152.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highGain", "High Gain", juce::NormalisableRange<float>(-12.0f, 12.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highFreq", "High Freq", juce::NormalisableRange<float>(5000.0f, 20000.0f, 1.0f), 7044.0f));
    
    // Imager - 100% (estéreo normal)
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowWidth", "Low Width", juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midWidth", "Mid Width", juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highWidth", "High Width", juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 100.0f));
    
    // Tape - Apagado
    params.push_back(std::make_unique<juce::AudioParameterFloat>("tapeDrive", "Tape Drive", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("warmth", "Warmth", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("dryWet", "Dry/Wet", juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    
    // Compresor - Muy sutil (casi inactivo)
    params.push_back(std::make_unique<juce::AudioParameterFloat>("threshold", "Threshold", juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ratio", "Ratio", juce::NormalisableRange<float>(1.0f, 20.0f, 0.01f), 1.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f), 30.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release", juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f), 250.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("makeup", "Makeup Gain", juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 0.0f));
    
    // Limiter - Neutro
    params.push_back(std::make_unique<juce::AudioParameterFloat>("inputGain", "Input Gain", juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("truePeak", "True Peak Ceiling", juce::NormalisableRange<float>(-1.0f, 0.0f, 0.1f), -0.3f));
    
    params.push_back(std::make_unique<juce::AudioParameterBool>("active", "Active", true));
    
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

SynthRitualMasteringProcessor::~SynthRitualMasteringProcessor() {}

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
    currentSampleRate = sampleRate;
    
    lowGainParam = parameters.getRawParameterValue("lowGain");
    lowFreqParam = parameters.getRawParameterValue("lowFreq");
    midGainParam = parameters.getRawParameterValue("midGain");
    midFreqParam = parameters.getRawParameterValue("midFreq");
    highGainParam = parameters.getRawParameterValue("highGain");
    highFreqParam = parameters.getRawParameterValue("highFreq");

    thresholdParam = parameters.getRawParameterValue("threshold");
    ratioParam = parameters.getRawParameterValue("ratio");
    attackParam = parameters.getRawParameterValue("attack");
    releaseParam = parameters.getRawParameterValue("release");
    makeupParam = parameters.getRawParameterValue("makeup");

    tapeDriveParam = parameters.getRawParameterValue("tapeDrive");
    warmthParam = parameters.getRawParameterValue("warmth");
    midWidthParam = parameters.getRawParameterValue("midWidth");

    inputGainParam = parameters.getRawParameterValue("inputGain");
    truePeakParam = parameters.getRawParameterValue("truePeak");
    activeParam = parameters.getRawParameterValue("active");

    processorChain.template get<4>().driveParam = tapeDriveParam;
    processorChain.template get<6>().widthParam = midWidthParam;
    
    processorChain.template get<0>().coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(sampleRate, 100.0f, 0.707f, 1.0f);
    processorChain.template get<1>().coefficients = juce::dsp::IIR::Coefficients<float>::makePeakFilter(sampleRate, 1152.0f, 1.0f, 1.0f);
    processorChain.template get<2>().coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(sampleRate, 7044.0f, 0.707f, 1.0f);
    
    float warmthCutoff = 20000.0f - (warmthParam->load() / 100.0f) * 18000.0f;
    processorChain.template get<5>().coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(sampleRate, warmthCutoff);

    auto& comp = processorChain.template get<3>();
    comp.setThreshold(-18.0f);
    comp.setRatio(4.0f);
    comp.setAttack(0.03f);
    comp.setRelease(0.25f);
    
    processorChain.template get<7>().setGainDecibels(3.0f);
    processorChain.template get<8>().setThreshold(-0.3f);
    
    processorChain.reset();
    processorChain.prepare({ sampleRate, (juce::uint32)samplesPerBlock, 2 });
}

void SynthRitualMasteringProcessor::releaseResources() {}

void SynthRitualMasteringProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    (void)midiMessages;
    
    // FIX: Verificación de seguridad para evitar crash si los parámetros no están inicializados
    if (activeParam == nullptr)
        return;
    
    if (activeParam->load() < 0.5f)
        return;

    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());

    // FIX: Verificación de nullptr antes de usar cada parámetro
    float lowGain = lowGainParam != nullptr ? lowGainParam->load() : 0.0f;
    float lowFreq = lowFreqParam != nullptr ? lowFreqParam->load() : 100.0f;
    float midGain = midGainParam != nullptr ? midGainParam->load() : 0.0f;
    float midFreq = midFreqParam != nullptr ? midFreqParam->load() : 1152.0f;
    float highGain = highGainParam != nullptr ? highGainParam->load() : 0.0f;
    float highFreq = highFreqParam != nullptr ? highFreqParam->load() : 7044.0f;

    if (std::abs(lowGain - prevLowGain) > epsilon || std::abs(lowFreq - prevLowFreq) > epsilon)
    {
        float gainLinear = std::pow(10.0f, lowGain / 20.0f);
        processorChain.template get<0>().coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate, lowFreq, 0.707f, gainLinear);
        prevLowGain = lowGain; prevLowFreq = lowFreq;
    }
    if (std::abs(midGain - prevMidGain) > epsilon || std::abs(midFreq - prevMidFreq) > epsilon)
    {
        float gainLinear = std::pow(10.0f, midGain / 20.0f);
        processorChain.template get<1>().coefficients = juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate, midFreq, 1.0f, gainLinear);
        prevMidGain = midGain; prevMidFreq = midFreq;
    }
    if (std::abs(highGain - prevHighGain) > epsilon || std::abs(highFreq - prevHighFreq) > epsilon)
    {
        float gainLinear = std::pow(10.0f, highGain / 20.0f);
        processorChain.template get<2>().coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate, highFreq, 0.707f, gainLinear);
        prevHighGain = highGain; prevHighFreq = highFreq;
    }

    auto& comp = processorChain.template get<3>();
    comp.setThreshold(thresholdParam != nullptr ? thresholdParam->load() : -18.0f);
    comp.setRatio(ratioParam != nullptr ? ratioParam->load() : 4.0f);
    comp.setAttack((attackParam != nullptr ? attackParam->load() : 30.0f) / 1000.0f);
    comp.setRelease((releaseParam != nullptr ? releaseParam->load() : 250.0f) / 1000.0f);

    float warmth = warmthParam != nullptr ? warmthParam->load() : 40.0f;
    if (std::abs(warmth - prevWarmth) > epsilon)
    {
        float cutoff = 20000.0f - (warmth / 100.0f) * 18000.0f;
        processorChain.template get<5>().coefficients = juce::dsp::IIR::Coefficients<float>::makeLowPass(currentSampleRate, cutoff);
        prevWarmth = warmth;
    }

    float makeupGain = makeupParam != nullptr ? makeupParam->load() : 3.0f;
    float inputGain = inputGainParam != nullptr ? inputGainParam->load() : 4.0f;
    processorChain.template get<7>().setGainDecibels(makeupGain + inputGain);
    processorChain.template get<8>().setThreshold(truePeakParam != nullptr ? truePeakParam->load() : -0.3f);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    processorChain.process(context);

    // Calcular el nivel de pico (Peak) en dB para los medidores
    float maxL = 0.0f, maxR = 0.0f;
    for (int i = 0; i < buffer.getNumSamples(); ++i)
    {
        maxL = std::max(maxL, std::abs(buffer.getSample(0, i)));
        maxR = std::max(maxR, std::abs(buffer.getSample(1, i)));
    }
    outputLevelLeft.store(juce::Decibels::gainToDecibels(maxL, -100.0f));
    outputLevelRight.store(juce::Decibels::gainToDecibels(maxR, -100.0f));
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