#pragma once

#include <JuceHeader.h>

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
    void setCurrentProgram (int index) override {}
    const juce::String getProgramName (int index) override { return {}; }
    void changeProgramName (int index, const juce::String& newName) override {}

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Parámetros del plugin
    juce::AudioProcessorValueTreeState parameters;

private:s
    // Módulos DSP
    juce::dsp::ProcessorChain<
        juce::dsp::Gain<float>,          // Input gain
        juce::dsp::Gain<float>,          // Output gain
        juce::dsp::Limiter<float>        // Limiter final
    > processorChain;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringProcessor)
};