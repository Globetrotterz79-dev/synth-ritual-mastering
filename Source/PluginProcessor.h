#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

// Procesador personalizado para la Saturación de Cinta
class TapeSaturation : public juce::dsp::ProcessorBase
{
public:
    void prepare (const juce::dsp::ProcessSpec&) override {}
    
    void process (const juce::dsp::ProcessContextReplacing<float>& context) override
    {
        auto& block = context.getOutputBlock();
        float drive = driveParam != nullptr ? driveParam->load() : 0.0f;
        float gain = 1.0f + (drive / 100.0f) * 5.0f; // Factor de saturación

        for (int ch = 0; ch < block.getNumChannels(); ++ch)
        {
            float* channelData = block.getChannelPointer(ch);
            for (int i = 0; i < block.getNumSamples(); ++i)
            {
                // Aplicar saturación suave (Soft Clipping)
                channelData[i] = std::tanh(channelData[i] * gain);
            }
        }
    }

    void reset() override {}

    std::atomic<float>* driveParam = nullptr;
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

    // Cadena actualizada: EQs -> Comp -> Tape -> Warmth -> Gain -> Limiter
    juce::dsp::ProcessorChain<
        EQFilter,                      // 0: Low Shelf
        EQFilter,                      // 1: Mid Peaking
        EQFilter,                      // 2: High Shelf
        juce::dsp::Compressor<float>,  // 3: Bus Compressor
        TapeSaturation,                // 4: Tape Drive
        EQFilter,                      // 5: Warmth (LowPass)
        juce::dsp::Gain<float>,        // 6: Output Gain
        juce::dsp::Limiter<float>      // 7: Limiter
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
