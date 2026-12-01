#pragma once

#include <juce_audio_basics/juce_audio_basics.h>
#include <juce_audio_devices/juce_audio_devices.h>
#include <juce_audio_formats/juce_audio_formats.h>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_dsp/juce_dsp.h>

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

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

    // Chain: LowShelf -> MidPeaking -> HighShelf -> Gain -> Limiter
    juce::dsp::ProcessorChain<
        EQFilter,                  // 0: Low Shelf
        EQFilter,                  // 1: Mid Peaking
        EQFilter,                  // 2: High Shelf
        juce::dsp::Gain<float>,    // 3: Output Gain
        juce::dsp::Limiter<float>  // 4: Limiter
    > processorChain;

    double currentSampleRate = 44100.0;

    // Valores anteriores para evitar recalcular si no cambian
    float prevLowGain = 0.0f, prevLowFreq = 0.0f;
    float prevMidGain = 0.0f, prevMidFreq = 0.0f;
    float prevHighGain = 0.0f, prevHighFreq = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringProcessor)
};
