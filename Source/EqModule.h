#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class EqModule
{
public:
    EqModule() = default;
    ~EqModule() = default;

    void prepare(double sampleRate, int samplesPerBlock)
    {
        juce::dsp::ProcessSpec spec;
        spec.sampleRate = sampleRate;
        spec.maximumBlockSize = (juce::uint32)samplesPerBlock;
        spec.numChannels = 2;

        eqChain.prepare(spec);

        // Low shelf - Q bajo para graves pronunciados
        auto& lowFilter = eqChain.get<0>();
        lowFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(
            sampleRate, 100.0f, 0.5f, juce::Decibels::decibelsToGain(0.0f));

        // Peaking (mid)
        auto& midFilter = eqChain.get<1>();
        midFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makePeakFilter(
            sampleRate, 1152.0f, 1.0f, juce::Decibels::decibelsToGain(0.0f));

        // High shelf
        auto& highFilter = eqChain.get<2>();
        highFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
            sampleRate, 7044.0f, 0.5f, juce::Decibels::decibelsToGain(0.0f));
    }

    void process(juce::AudioBuffer<float>& buffer, float sr,
                 float lowGainDB, float lowFreq,
                 float midGainDB, float midFreq,
                 float highGainDB, float highFreq)
    {
        auto& lowFilter = eqChain.get<0>();
        lowFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(
            sr, lowFreq, 0.5f, juce::Decibels::decibelsToGain(lowGainDB));

        auto& midFilter = eqChain.get<1>();
        midFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makePeakFilter(
            sr, midFreq, 1.0f, juce::Decibels::decibelsToGain(midGainDB));

        auto& highFilter = eqChain.get<2>();
        highFilter.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(
            sr, highFreq, 0.5f, juce::Decibels::decibelsToGain(highGainDB));

        juce::dsp::AudioBlock<float> block(buffer);
        juce::dsp::ProcessContextReplacing<float> context(block);
        eqChain.process(context);
    }

private:
    juce::dsp::ProcessorChain<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Filter<float>
    > eqChain;
};