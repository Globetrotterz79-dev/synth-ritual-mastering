#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

// Procesador personalizado para Saturación de Cinta
class TapeSaturation : public juce::dsp::ProcessorBase
{
public:
    void prepare (const juce::dsp::ProcessSpec&) override {}
    
    void process (const juce::dsp::ProcessContextReplacing<float>& context) override
    {
        auto& block = context.getOutputBlock();
        float drive = driveParam != nullptr ? driveParam->load() : 0.0f;
        float gain = 1.0f + (drive / 100.0f) * 5.0f;

        for (int ch = 0; ch < block.getNumChannels(); ++ch)
        {
            float* channelData = block.getChannelPointer(ch);
            for (int i = 0; i < block.getNumSamples(); ++i)
            {
                channelData[i] = std::tanh(channelData[i] * gain);
            }
        }
    }

    void reset() override {}
    std::atomic<float>* driveParam = nullptr;
};

// Procesador personalizado para Stereo Imager (Mid/Side)
class StereoImager : public juce::dsp::ProcessorBase
{
public:
    void prepare (const juce::dsp::ProcessSpec&) override {}
    
    void process (const juce::dsp::ProcessContextReplacing<float>& context) override
    {
        auto& block = context.getOutputBlock();
        if (block.getNumChannels() < 2) return; // Solo funciona en estéreo

        float width = widthParam != nullptr ? widthParam->load() : 100.0f;
        float widthFactor = width / 100.0f; // 1.0 = normal, 2.0 = doble ancho, 0.0 = mono

        for (int i = 0; i < block.getNumSamples(); ++i)
        {
            float L = block.getSample(0, i);
            float R = block.getSample(1, i);
            
            // Convertir a Mid/Side
            float M = (L + R) * 0.5f;
            float S = (L - R) * 0.5f;
            
            // Ajustar el ancho (Side)
            S *= widthFactor;
            
            // Volver a Izquierda/Derecha
            block.setSample(0, i, M + S);
            block.setSample(1, i, M - S);
        }
    }

    void reset() override {}
    std::atomic<float>* widthParam = nullptr;
};

class SynthRitualMasteringProcessor : public juce::AudioProcessor
{
public:
    SynthRitualMasteringProcessor();
    ~SynthRitualMasteringProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;
    void processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }
    const juce::String getName() const override { return JucePlugin_Name; }

    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram (int index) override { (void)index; }
    const juce::String getProgramName (int index) override { (void)index; return {}; }
    void changeProgramName (int index, const juce::String& newName) override { (void)index; (void)newName; }

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;

private:
    using EQFilter = juce::dsp::IIR::Filter<float>;

    // Cadena actualizada: EQs -> Comp -> Tape -> Warmth -> Imager -> Gain -> Limiter
    juce::dsp::ProcessorChain<
        EQFilter,                      // 0: Low Shelf
        EQFilter,                      // 1: Mid Peaking
        EQFilter,                      // 2: High Shelf
        juce::dsp::Compressor<float>,  // 3: Bus Compressor
        TapeSaturation,                // 4: Tape Drive
        EQFilter,                      // 5: Warmth (LowPass)
        StereoImager,                  // 6: Stereo Width
        juce::dsp::Gain<float>,        // 7: Output Gain
        juce::dsp::Limiter<float>      // 8: Limiter
    > processorChain;

    double currentSampleRate = 44100.0;

    // Punteros atómicos
    std::atomic<float>* lowGainParam = nullptr;
    std::atomic<float>* lowFreqParam = nullptr;
    std::atomic<float>* midGainParam = nullptr;
    std::atomic<float>* midFreqParam = nullptr;
    std::atomic<float>* highGainParam = nullptr;
    std::atomic<float>* highFreqParam = nullptr;

    std::atomic<float>* thresholdParam = nullptr;
    std::atomic<float>* ratioParam = nullptr;
    std::atomic<float>* attackParam = nullptr;
    std::atomic<float>* releaseParam = nullptr;
    std::atomic<float>* makeupParam = nullptr;

    std::atomic<float>* tapeDriveParam = nullptr;
    std::atomic<float>* warmthParam = nullptr;
    std::atomic<float>* midWidthParam = nullptr; // Usamos Mid Width como control principal

    std::atomic<float>* inputGainParam = nullptr;
    std::atomic<float>* truePeakParam = nullptr;

    // Valores anteriores
    float prevLowGain = 0.0f, prevLowFreq = 100.0f;
    float prevMidGain = 0.0f, prevMidFreq = 1152.0f;
    float prevHighGain = 0.0f, prevHighFreq = 7044.0f;
    float prevWarmth = 40.0f;

    static constexpr float epsilon = 0.001f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringProcessor)
};
