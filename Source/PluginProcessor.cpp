#include "PluginProcessor.h"
#include "PluginEditor.h"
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
    
    // NUEVO: Parámetros de Q (Ancho de banda) para la EQ
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowQ", "Low Q", 
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f), 0.7f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midQ", "Mid Q", 
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f), 1.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highQ", "High Q", 
        juce::NormalisableRange<float>(0.1f, 10.0f, 0.01f), 0.7f));
    // Imager
    params.push_back(std::make_unique<juce::AudioParameterFloat>("lowWidth", "Low Width", 
        juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("midWidth", "Mid Width", 
        juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 115.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("highWidth", "High Width", 
        juce::NormalisableRange<float>(0.0f, 200.0f, 0.1f), 130.0f));
    
    // Tape - valores por defecto
    params.push_back(std::make_unique<juce::AudioParameterFloat>("tapeDrive", "Tape Drive", 
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 22.0f));  // <-- 22% por defecto
    params.push_back(std::make_unique<juce::AudioParameterFloat>("warmth", "Warmth / Bias", 
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 0.0f));   // <-- 0% por defecto (agudo)
    params.push_back(std::make_unique<juce::AudioParameterFloat>("dryWet", "Dry/Wet", 
        juce::NormalisableRange<float>(0.0f, 100.0f, 0.1f), 100.0f));
    
    // Bus Compressor - botón ACTIVE
    params.push_back(std::make_unique<juce::AudioParameterBool>("compActive", "Compressor Active", true));
    
    // Limiter - botón ACTIVE
    params.push_back(std::make_unique<juce::AudioParameterBool>("limiterActive", "Limiter Active", true));   
    
    // Bus Compressor
    params.push_back(std::make_unique<juce::AudioParameterFloat>("threshold", "Threshold", 
        juce::NormalisableRange<float>(-60.0f, 0.0f, 0.1f), -20.0f)); // Tu valor: -20 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>("ratio", "Ratio", 
        juce::NormalisableRange<float>(1.0f, 20.0f, 0.1f), 3.0f));    // Tu valor: 3 :1
    params.push_back(std::make_unique<juce::AudioParameterFloat>("attack", "Attack", 
        juce::NormalisableRange<float>(0.1f, 100.0f, 0.1f), 15.0f));  // Tu valor: 15 ms
    params.push_back(std::make_unique<juce::AudioParameterFloat>("release", "Release", 
        juce::NormalisableRange<float>(10.0f, 1000.0f, 1.0f), 100.0f)); // Tu valor: 100 ms
    params.push_back(std::make_unique<juce::AudioParameterFloat>("makeup", "Makeup Gain", 
        juce::NormalisableRange<float>(0.0f, 24.0f, 0.1f), 0.0f));    // Tu valor: 0 dB
    
    // Limiter
    params.push_back(std::make_unique<juce::AudioParameterFloat>("inputGain", "Input Gain", 
        juce::NormalisableRange<float>(-24.0f, 24.0f, 0.1f), 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("truePeak", "True Peak Ceiling", 
        juce::NormalisableRange<float>(-1.0f, 0.0f, 0.1f), -0.3f));
    
    params.push_back(std::make_unique<juce::AudioParameterBool>("active", "Active", true));
    
    // Botón activo específico para la EQ
    params.push_back(std::make_unique<juce::AudioParameterBool>("eqActive", "EQ Active", true));
    
    // Botón activo específico para el Stereo Imager
    params.push_back(std::make_unique<juce::AudioParameterBool>("imagerActive", "Imager Active", true));
    
    // Botón activo específico para la Tape Saturation
    params.push_back(std::make_unique<juce::AudioParameterBool>("tapeActive", "Tape Active", true));
    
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
    // ===== EQ: delegamos al módulo =====
    eqModule.prepare(sampleRate, samplesPerBlock);

    // ===== Spectrum Analyzer: conectar Sample Rate real =====
    spectrumAnalyzer.prepare(sampleRate, samplesPerBlock);
    // ===== Limiter =====
    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
    spec.numChannels = 2;
    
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

    // Reset del estado del filtro de calidez (Tape) <-- NUEVO
    tapeLPFL = 0.0f;
    tapeLPFR = 0.0f;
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
    
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear(i, 0, buffer.getNumSamples());
    
    auto* activeParam = parameters.getRawParameterValue("active");
    bool isActive = activeParam ? (activeParam->load() > 0.5f) : true;
    
    if (!isActive)
        return;
    
    const int numSamples = buffer.getNumSamples();
    const float sr = (float)getSampleRate();
    
    float* leftData = buffer.getWritePointer(0);
    float* rightData = buffer.getWritePointer(1);
    
    // ===== 1. INPUT GAIN =====
    auto* inputGainP = parameters.getRawParameterValue("inputGain");
    float inputGainDB = inputGainP ? inputGainP->load() : 0.0f;
    float inputGainLinear = juce::Decibels::decibelsToGain(inputGainDB);
    buffer.applyGain(inputGainLinear);
    
    // ===== 2. EQ MULTIBAND (con bypass independiente y control de Q) =====
    bool isEqActive = *parameters.getRawParameterValue("eqActive") > 0.5f;
    
    if (isEqActive)
    {
        auto* lowGainP = parameters.getRawParameterValue("lowGain");
        auto* lowFreqP = parameters.getRawParameterValue("lowFreq");
        auto* lowQP = parameters.getRawParameterValue("lowQ");
        auto* midGainP = parameters.getRawParameterValue("midGain");
        auto* midFreqP = parameters.getRawParameterValue("midFreq");
        auto* midQP = parameters.getRawParameterValue("midQ");
        auto* highGainP = parameters.getRawParameterValue("highGain");
        auto* highFreqP = parameters.getRawParameterValue("highFreq");
        auto* highQP = parameters.getRawParameterValue("highQ");
        
        float lowGainDB = lowGainP ? lowGainP->load() : 0.0f;
        float lowFreq = lowFreqP ? lowFreqP->load() : 100.0f;
        float lowQ = lowQP ? lowQP->load() : 0.7f;
        float midGainDB = midGainP ? midGainP->load() : 0.0f;
        float midFreq = midFreqP ? midFreqP->load() : 1152.0f;
        float midQ = midQP ? midQP->load() : 1.0f;
        float highGainDB = highGainP ? highGainP->load() : 0.0f;
        float highFreq = highFreqP ? highFreqP->load() : 7044.0f;
        float highQ = highQP ? highQP->load() : 0.7f;
        
        // Delegamos el procesamiento al módulo (ahora con Q)
        eqModule.process(buffer, sr, lowGainDB, lowFreq, lowQ, midGainDB, midFreq, midQ, highGainDB, highFreq, highQ);
    }
    // ===== 3. STEREO IMAGER (con bypass independiente) =====
    bool isImagerActive = *parameters.getRawParameterValue("imagerActive") > 0.5f;
    
    if (isImagerActive)
    {
        auto* lowWidthP = parameters.getRawParameterValue("lowWidth");
        auto* midWidthP = parameters.getRawParameterValue("midWidth");
        auto* highWidthP = parameters.getRawParameterValue("highWidth");
        
        float lowWidth = lowWidthP ? lowWidthP->load() / 100.0f : 0.0f;
        float midWidth = midWidthP ? midWidthP->load() / 100.0f : 1.15f;
        float highWidth = highWidthP ? highWidthP->load() / 100.0f : 1.30f;
        
        float avgWidth = (lowWidth + midWidth + highWidth) / 3.0f;
        
        for (int i = 0; i < numSamples; ++i)
        {
            float L = leftData[i];
            float R = rightData[i];
            
            float mid = (L + R) * 0.5f;
            float side = (L - R) * 0.5f;
            
            side *= avgWidth;
            
            leftData[i] = mid + side;
            rightData[i] = mid - side;
        }
    }
    
    // ===== 4. TAPE SATURATION (con bypass independiente) =====
    bool isTapeActive = *parameters.getRawParameterValue("tapeActive") > 0.5f;
    
    if (isTapeActive)
    {
        auto* tapeDriveP = parameters.getRawParameterValue("tapeDrive");
        auto* warmthP = parameters.getRawParameterValue("warmth");
        auto* dryWetP = parameters.getRawParameterValue("dryWet");

        float drive = tapeDriveP ? tapeDriveP->load() / 100.0f : 0.0f;
        float warmth = warmthP ? warmthP->load() / 100.0f : 0.0f;
        float dryWet = dryWetP ? dryWetP->load() / 100.0f : 1.0f;

        float preGain = 1.0f + drive * 29.0f;
        float cutoffHz = 20000.0f * std::pow(0.025f, warmth);
        float alpha = 1.0f - std::exp(-2.0f * 3.14159265f * cutoffHz / sr);
        alpha = juce::jlimit(0.0f, 0.95f, alpha);
        float outputGain = juce::Decibels::decibelsToGain(-7.0f) / (1.0f + drive * 5.0f);

        if (drive > 0.001f || warmth > 0.001f)
        {
            for (int i = 0; i < numSamples; ++i)
            {
                float L = leftData[i];
                float R = rightData[i];

                float hotL = L * preGain;
                float hotR = R * preGain;

                float satL = std::tanh(hotL * 0.5f) * 2.0f;
                float satR = std::tanh(hotR * 0.5f) * 2.0f;

                float squareL = std::tanh(hotL * 2.0f);
                float squareR = std::tanh(hotR * 2.0f);
                satL = satL * 0.7f + squareL * 0.3f * drive;
                satR = satR * 0.7f + squareR * 0.3f * drive;

                satL *= outputGain;
                satR *= outputGain;

                tapeLPFL += alpha * (satL - tapeLPFL);
                tapeLPFR += alpha * (satR - tapeLPFR);

                leftData[i] = L * (1.0f - dryWet) + tapeLPFL * dryWet;
                rightData[i] = R * (1.0f - dryWet) + tapeLPFR * dryWet;
            }
        }
    }
    
    // ===== 5. BUS COMPRESSOR (MODO REAL - SIN AUTO-MAKEUP) =====
    auto* compActiveP = parameters.getRawParameterValue("compActive");
    bool isCompActive = compActiveP ? (*compActiveP > 0.5f) : true;

    if (isCompActive)
    {
        auto* thresholdP = parameters.getRawParameterValue("threshold");
        auto* ratioP = parameters.getRawParameterValue("ratio");
        auto* attackP = parameters.getRawParameterValue("attack");
        auto* releaseP = parameters.getRawParameterValue("release");
        auto* makeupP = parameters.getRawParameterValue("makeup");

        float thresholdDB = thresholdP ? thresholdP->load() : -18.0f;
        float ratio = ratioP ? ratioP->load() : 2.0f;
        float attackMs = attackP ? attackP->load() : 30.0f;
        float releaseMs = releaseP ? releaseP->load() : 250.0f;
        float makeupDB = makeupP ? makeupP->load() : 0.0f;

        float attackCoeff = 1.0f - std::exp(-1.0f / (sr * attackMs * 0.001f));
        float releaseCoeff = 1.0f - std::exp(-1.0f / (sr * releaseMs * 0.001f));
        float thresholdLinear = juce::Decibels::decibelsToGain(thresholdDB);

        float totalGR = 0.0f;
        int grSamples = 0;

        for (int i = 0; i < numSamples; ++i)
        {
            float L = leftData[i];
            float R = rightData[i];
            float level = std::max(std::abs(L), std::abs(R));

            if (level > compEnvelope)
                compEnvelope += attackCoeff * (level - compEnvelope);
            else
                compEnvelope += releaseCoeff * (level - compEnvelope);

            float gr = 1.0f;
            float grDB = 0.0f;

            if (compEnvelope > thresholdLinear)
            {
                float overDB = juce::Decibels::gainToDecibels(compEnvelope) - thresholdDB;
                grDB = overDB * (1.0f - 1.0f / ratio);
                gr = juce::Decibels::decibelsToGain(-grDB);
                totalGR += grDB;
                grSamples++;
            }

            leftData[i] = L * gr;
            rightData[i] = R * gr;
        }

        // SOLO MAKEUP MANUAL (Para que notes el efecto real)
        float makeupLinear = juce::Decibels::decibelsToGain(makeupDB);
        buffer.applyGain(makeupLinear);

        // Actualizar medidor
        float avgReduction = grSamples > 0 ? (totalGR / grSamples) : 0.0f;
        float avgGRneg = -avgReduction;
        float currentGR = gainReductionDB.load();
        float newGR = currentGR * 0.7f + avgGRneg * 0.3f;
        gainReductionDB.store(newGR);
    }
    else
    {
        gainReductionDB.store(0.0f);
    }
    
    // ===== 6. TRUE PEAK LIMITER =====
    auto* limiterActiveP = parameters.getRawParameterValue("limiterActive");
    bool isLimiterActive = limiterActiveP ? (*limiterActiveP > 0.5f) : true;

    if (isLimiterActive)
    {
        auto* inputGainP = parameters.getRawParameterValue("inputGain");
        auto* truePeakP = parameters.getRawParameterValue("truePeak");

        float inputGainDB = inputGainP ? inputGainP->load() : 0.0f;
        float ceilingDB = truePeakP ? truePeakP->load() : -0.3f;

        // Medir nivel ANTES del limiter
        float levelBefore = buffer.getRMSLevel(0, 0, buffer.getNumSamples());

        // Aplicar Input Gain
        if (inputGainDB != 0.0f)
        {
            float inputGainLinear = juce::Decibels::decibelsToGain(inputGainDB);
            buffer.applyGain(inputGainLinear);
        }

        // Configurar y procesar el limiter
        limiter.setThreshold(ceilingDB);
        
        juce::dsp::AudioBlock<float> limiterBlock(buffer);
        juce::dsp::ProcessContextReplacing<float> limiterContext(limiterBlock);
        limiter.process(limiterContext);

        // Medir nivel DESPUÉS del limiter
        float levelAfter = buffer.getRMSLevel(0, 0, buffer.getNumSamples());

        // Calcular Gain Reduction en dB (negativo)
        float grDB = 0.0f;
        if (levelBefore > 0.0001f)
        {
            float beforeDB = juce::Decibels::gainToDecibels(levelBefore);
            float afterDB = juce::Decibels::gainToDecibels(levelAfter);
            grDB = afterDB - beforeDB; // Será negativo si hay reducción
        }

        // Actualizar el medidor con suavizado
        float currentGR = limGainReduction.load();
        float newGR = currentGR * 0.7f + grDB * 0.3f;
        limGainReduction.store(newGR);
    }
    else
    {
        limGainReduction.store(0.0f);
    }

    // ===== 7. SPECTRUM ANALYZER (Al final de la cadena) =====
    spectrumAnalyzer.process(buffer);
    
    // ===== MEDIDORES DE NIVEL =====
    float maxL = 0.0f, maxR = 0.0f;
    for (int i = 0; i < numSamples; ++i)
    {
        maxL = std::max(maxL, std::abs(leftData[i]));
        maxR = std::max(maxR, std::abs(rightData[i]));
    }
    outputLevelLeft.store(juce::Decibels::gainToDecibels(maxL, -60.0f));
    outputLevelRight.store(juce::Decibels::gainToDecibels(maxR, -60.0f));
}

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