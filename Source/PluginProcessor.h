#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <atomic>
#include "EqModule.h"
#include "SpectrumAnalyzerModule.h"

class SynthRitualMasteringProcessor : public juce::AudioProcessor
{
public:
    SynthRitualMasteringProcessor();
    ~SynthRitualMasteringProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi() const override { return false; }
    bool producesMidi() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }
    int getNumPrograms() override { return 1; }
    int getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState parameters;
    SpectrumAnalyzerModule spectrumAnalyzer;

    // Variables atómicas para la UI (medidores)
    std::atomic<float> outputLevelLeft{0.0f};
    std::atomic<float> outputLevelRight{0.0f};
    std::atomic<float> compGainReduction{0.0f};
    std::atomic<float> limGainReduction{0.0f};
    std::atomic<float> gainReductionDB{0.0f};

private:
    // NUEVO: Módulo de EQ (antes era eqChain directamente)
    EqModule eqModule;

    // Limitador
    juce::dsp::Limiter<float> limiter;

    // Buffer auxiliar para Mid-Side
    juce::AudioBuffer<float> msBuffer;

    // Envelope del compresor
    float compEnvelope;

    // Estado del filtro de calidez (Tape Saturation) <-- NUEVO
    float tapeLPFL = 0.0f;
    float tapeLPFR = 0.0f;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SynthRitualMasteringProcessor)
};