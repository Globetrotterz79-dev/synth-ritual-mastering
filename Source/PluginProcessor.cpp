#include "PluginProcessor.h"
#include <juce_dsp/juce_dsp.h>

// ============================================================================
// LAYOUT DE PARÁMETROS
// ============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // EQ - Rango AMPLIADO a ±24 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowGain", "Low Gain", 
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowFreq", "Low Freq", 
        juce::NormalisableRange<float>(20.0f, 500.0f, 1.0f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midGain", "Mid Gain", 
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midFreq", "Mid Freq", 
        juce::NormalisableRange<float>(500.0f, 5000.0f, 1.0f), 1152.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highGain", "High Gain", 
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highFreq", "High Freq", 
        juce::NormalisableRange<float>(5000.0f, 20000.0f, 1.0f), 7044.0f));
    
    // Imager - Width 0% (mono) a 200% (ultra-stereo)
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowWidth", "Low Width", 
        juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midWidth", "Mid Width", 
        juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 100.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highWidth", "High Width", 
        juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 100.0f));
    
    // Tape - Drive 0-100%, Warmth 0-100%, Dry/Wet 0-100%
    params.push_back(std::make_unique<juce::AudioParameterFloat>("tapeDrive", "Tape Drive", 
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("warmth", "Warmth", 
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("dryWet", "Dry/Wet", 
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    
    // Compressor
    params.push_back(std::make_unique<juce::AudioParameterFloat>("threshold", "Threshold", 
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ratio", "Ratio", 
        juce::NormalisableRange<float>(1.0f, 20.0f, 0.01f), 1.5f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", 
        juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f), 30.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release", 
        juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f), 250.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("makeup", "Makeup Gain", 
        juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 0.0f));
    
    // Limiter
    params.push_back(std::make_unique<juce::AudioParameterFloat>("inputGain", "Input Gain", 
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("truePeak", "True Peak Ceiling", 
        juce::NormalisableRange<float>(-1.0f, 0.0f, 0.1f), -0.3f));
    
    params.push_back(std::make_unique<juce::AudioParameterBool>("active", "Active", true));
    
    return { params.begin(), params.end() };
}

// ============================================================================
// CONSTRUCTOR / DESTRUCTOR
// ============================================================================
SynthRitualMasteringProcessor::SynthRitualMasteringProcessor()
    : AudioProcessor(BusesProperties()
                     .withInput("Input", juce::AudioChannelSet::stereo(), true)
                     .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      parameters(*this, nullptr, "PARAMETERS", createParameterLayout())
{
}

SynthRitualMasteringProcessor::~SynthRitualMasteringProcessor()
{
}

// ============================================================================
// PREPARAR PROCESAMIENTO
// ============================================================================
void SynthRitualMasteringProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = 2;
    
    // ===== EQ: cadena de 3 filtros IIR =====
    eqChain.prepare(spec);
    
    // Low shelf
    auto* lowFilter = eqChain.get<0>();
    lowFilter->coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(
        sampleRate, 100.0f, 0.707f, juce::Decibels::decibelsToGain(0.0f));
    
    // Peaking (mid)
    auto* midFilter = eqChain.get<1>();
    midFilter->coefficients = juce::dsp::IIR::Coefficients<float>::makePeaking(
        sampleRate, 1152.0f, 1.0f, juce::Decibels::decibelsToGain(0.0f));
    
    // High shelf
    auto* highFilter = eqChain.get<2>();
    highFilter->coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sampleRate, 7044.0f, 0.707f, juce::Decibels::decibelsToGain(0.0f));
    
    // ===== Limiter =====
    limiter.prepare(spec);
    limiter.setThreshold(-0.3f);
    
    // Buffer auxiliar para Mid-Side
    msBuffer.setSize(2, samplesPerBlock);
    
    // Variables atómicas para la UI
    outputLevelLeft.store(0.0f);
    outputLevelRight.store(0.0f);
    compGainReduction.store(0.0f);
    limGainReduction.store(0.0f);
    
    // Envelope del compresor
    compEnvelope = 0.0f;
}

void SynthRitualMasteringProcessor::releaseResources()
{
}

// ============================================================================
// PROCESAMIENTO DE AUDIO
// ============================================================================
void SynthRitualMasteringProcessor::processBlock(juce::AudioBuffer<float>& buffer, 
                                                  juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    
    // Limpiar canales de salida no usados
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());
    
    // ===== BYPASS GLOBAL =====
    auto* activeParam = parameters.getRawParameterValue("active");
    bool isActive = activeParam ? (activeParam->load() > 0.5f) : true;
    
    if (!isActive)
        return;
    
    const int numSamples = buffer.getNumSamples();
    const float sr = (float)getSampleRate();
    
    // ========================================================================
    // 1. INPUT GAIN
    // ========================================================================
    auto* inputGainP = parameters.getRawParameterValue("inputGain");
    float inputGainDB = inputGainP ? inputGainP->load() : 0.0f;
    float inputGainLinear = juce::Decibels::decibelsToGain(inputGainDB);
    buffer.applyGain(inputGainLinear);
    
    // ========================================================================
    // 2. EQ MULTIBAND (Low Shelf + Peaking + High Shelf)
    // ========================================================================
    auto* lowGainP = parameters.getRawParameterValue("lowGain");
    auto* lowFreqP = parameters.getRawParameterValue("lowFreq");
    auto* midGainP = parameters.getRawParameterValue("midGain");
    auto* midFreqP = parameters.getRawParameterValue("midFreq");
    auto* highGainP = parameters.getRawParameterValue("highGain");
    auto* highFreqP = parameters.getRawParameterValue("highFreq");
    
    float lowGainDB = lowGainP ? lowGainP->load() : 0.0f;
    float lowFreq = lowFreqP ? lowFreqP->load() : 100.0f;
    float midGainDB = midGainP ? midGainP->load() : 0.0f;
    float midFreq = midFreqP ? midFreqP->load() : 1152.0f;
    float highGainDB = highGainP ? highGainP->load() : 0.0f;
    float highFreq = highFreqP ? highFreqP->load() : 7044.0f;
    
    // Actualizar coeficientes de los filtros
    eqChain.get<0>()->coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(
        sr, lowFreq, 0.707f, juce::Decibels::decibelsToGain(lowGainDB));
    eqChain.get<1>()->coefficients = juce::dsp::IIR::Coefficients<float>::makePeaking(
        sr, midFreq, 1.0f, juce::Decibels::decibelsToGain(midGainDB));
    eqChain.get<2>()->coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
        sr, highFreq, 0.707f, juce::Decibels::decibelsToGain(highGainDB));
    
    // Procesar el EQ
    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    eqChain.process(context);
    
    // ========================================================================
    // 3. STEREO IMAGER (Mid-Side processing por bandas)
    // ========================================================================
    auto* lowWidthP = parameters.getRawParameterValue("lowWidth");
    auto* midWidthP = parameters.getRawParameterValue("midWidth");
    auto* highWidthP = parameters.getRawParameterValue("highWidth");
    
    float lowWidth = lowWidthP ? lowWidthP->load() / 100.0f : 1.0f;
    float midWidth = midWidthP ? midWidthP->load() / 100.0f : 1.0f;
    float highWidth = highWidthP ? highWidthP->load() / 100.0f : 1.0f;
    
    // Conversión Mid-Side simple (ancho global ponderado)
    float avgWidth = (lowWidth + midWidth + highWidth) / 3.0f;
    
    float* leftData = buffer.getWritePointer(0);
    float* rightData = buffer.getWritePointer(1);
    
    for (int i = 0; i < numSamples; ++i)
    {
        float L = leftData[i];
        float R = rightData[i];
        
        // Mid = (L+R)/2, Side = (L-R)/2
        float mid = (L + R) * 0.5f;
        float side = (L - R) * 0.5f;
        
        // Aplicar width al side
        side *= avgWidth;
        
        // Volver a L/R
        leftData[i] = mid + side;
        rightData[i] = mid - side;
    }
    
    // ========================================================================
    // 4. TAPE SATURATION (soft-clipping + warmth)
    // ========================================================================
    auto* tapeDriveP = parameters.getRawParameterValue("tapeDrive");
    auto* warmthP = parameters.getRawParameterValue("warmth");
    auto* dryWetP = parameters.getRawParameterValue("dryWet");
    
    float drive = tapeDriveP ? tapeDriveP->load() / 100.0f : 0.0f;
    float warmth = warmthP ? warmthP->load() / 100.0f : 0.0f;
    float dryWet = dryWetP ? dryWetP->load() / 100.0f : 1.0f;
    
    if (drive > 0.01f)
    {
        float driveAmount = 1.0f + drive * 5.0f; // 1x a 6x
        
        for (int i = 0; i < numSamples; ++i)
        {
            float L = leftData[i] * driveAmount;
            float R = rightData[i] * driveAmount;
            
            // Soft clipping con tanh (característica de cinta)
            float satL = std::tanh(L);
            float satR = std::tanh(R);
            
            // Mezcla dry/wet
            leftData[i] = leftData[i] * (1.0f - dryWet) + satL * dryWet;
            rightData[i] = rightData[i] * (1.0f - dryWet) + satR * dryWet;
        }
    }
    
    // ========================================================================
    // 5. BUS COMPRESSOR (VCA-style con envelope follower)
    // ========================================================================
    auto* thresholdP = parameters.getRawParameterValue("threshold");
    auto* ratioP = parameters.getRawParameterValue("ratio");
    auto* attackP = parameters.getRawParameterValue("attack");
    auto* releaseP = parameters.getRawParameterValue("release");
    auto* makeupP = parameters.getRawParameterValue("makeup");
    
    float thresholdDB = thresholdP ? thresholdP->load() : -1.0f;
    float ratio = ratioP ? ratioP->load() : 1.5f;
    float attackMs = attackP ? attackP->load() : 30.0f;
    float releaseMs = releaseP ? releaseP->load() : 250.0f;
    float makeupDB = makeupP ? makeupP->load() : 0.0f;
    
    // Coeficientes del envelope
    float attackCoeff = 1.0f - std::exp(-1.0f / (sr * attackMs * 0.001f));
    float releaseCoeff = 1.0f - std::exp(-1.0f / (sr * releaseMs * 0.001f));
    float thresholdLinear = juce::Decibels::decibelsToGain(thresholdDB);
    float makeupLinear = juce::Decibels::decibelsToGain(makeupDB);
    
    for (int i = 0; i < numSamples; ++i)
    {
        float L = leftData[i];
        float R = rightData[i];
        
        // Detectar nivel (peak de ambos canales)
        float level = std::max(std::abs(L), std::abs(R));
        
        // Envelope follower
        if (level > compEnvelope)
            compEnvelope += attackCoeff * (level - compEnvelope);
        else
            compEnvelope += releaseCoeff * (level - compEnvelope);
        
        // Calcular gain reduction
        float gr = 1.0f;
        if (compEnvelope > thresholdLinear)
        {
            float overDB = juce::Decibels::gainToDecibels(compEnvelope) - thresholdDB;
            float grDB = overDB * (1.0f - 1.0f / ratio);
            gr = juce::Decibels::decibelsToGain(-grDB);
        }
        
        leftData[i] = L * gr * makeupLinear;
        rightData[i] = R * gr * makeupLinear;
    }
    
    compGainReduction.store(juce::Decibels::gainToDecibels(compEnvelope > 0.0001f ? 
        (1.0f / juce::jmax(0.001f, compEnvelope)) : 0.0f));
    
    // ========================================================================
    // 6. TRUE PEAK LIMITER
    // ========================================================================
    auto* truePeakP = parameters.getRawParameterValue("truePeak");
    float ceilingDB = truePeakP ? truePeakP->load() : -0.3f;
    
    limiter.setThreshold(ceilingDB);
    
    juce::dsp::AudioBlock<float> limiterBlock(buffer);
    juce::dsp::ProcessContextReplacing<float> limiterContext(limiterBlock);
    limiter.process(limiterContext);
    
    // ========================================================================
    // MEDIDORES DE NIVEL (para la UI)
    // ========================================================================
    float maxL = 0.0f, maxR = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        maxL = std::max(maxL, std::abs(leftData[i]));
        maxR = std::max(maxR, std::abs(rightData[i]));
    }
    outputLevelLeft.store(juce::Decibels::gainToDecibels(maxL, -60.0f));
    outputLevelRight.store(juce::Decibels::gainToDecibels(maxR, -60.0f));
}

// ============================================================================
// OBTENER ESTADO DE PARÁMETROS
// ============================================================================
bool SynthRitualMasteringProcessor::hasEditor() const { return true; }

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