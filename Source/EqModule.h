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

        // Preparar cadenas para ambos canales
        eqChainLeft.prepare(spec);
        eqChainRight.prepare(spec);

        // Inicializar filtros para canal izquierdo
        initFilter(eqChainLeft.get<0>(), sampleRate, 100.0f, 0.5f, 0.0f, FilterType::LowShelf);
        initFilter(eqChainLeft.get<1>(), sampleRate, 1152.0f, 1.0f, 0.0f, FilterType::Peak);
        initFilter(eqChainLeft.get<2>(), sampleRate, 7044.0f, 0.5f, 0.0f, FilterType::HighShelf);

        // Inicializar filtros para canal derecho (idénticos)
        initFilter(eqChainRight.get<0>(), sampleRate, 100.0f, 0.5f, 0.0f, FilterType::LowShelf);
        initFilter(eqChainRight.get<1>(), sampleRate, 1152.0f, 1.0f, 0.0f, FilterType::Peak);
        initFilter(eqChainRight.get<2>(), sampleRate, 7044.0f, 0.5f, 0.0f, FilterType::HighShelf);
    }

    void process(juce::AudioBuffer<float>& buffer, float sr,
                 float lowGainDB, float lowFreq,
                 float midGainDB, float midFreq,
                 float highGainDB, float highFreq)
    {
        // Actualizar coeficientes para ambos canales (idénticos)
        updateFilter(eqChainLeft.get<0>(), sr, lowFreq, 0.5f, lowGainDB, FilterType::LowShelf);
        updateFilter(eqChainLeft.get<1>(), sr, midFreq, 1.0f, midGainDB, FilterType::Peak);
        updateFilter(eqChainLeft.get<2>(), sr, highFreq, 0.5f, highGainDB, FilterType::HighShelf);

        updateFilter(eqChainRight.get<0>(), sr, lowFreq, 0.5f, lowGainDB, FilterType::LowShelf);
        updateFilter(eqChainRight.get<1>(), sr, midFreq, 1.0f, midGainDB, FilterType::Peak);
        updateFilter(eqChainRight.get<2>(), sr, highFreq, 0.5f, highGainDB, FilterType::HighShelf);

        // Crear AudioBuffer temporal de 1 canal para procesar cada canal por separado
        juce::AudioBuffer<float> leftBuffer(buffer.getWritePointer(0), 1, buffer.getNumSamples());
        juce::AudioBuffer<float> rightBuffer(buffer.getWritePointer(1), 1, buffer.getNumSamples());

        // Procesar canal izquierdo
        juce::dsp::AudioBlock<float> leftBlock(leftBuffer);
        juce::dsp::ProcessContextReplacing<float> leftContext(leftBlock);
        eqChainLeft.process(leftContext);

        // Procesar canal derecho
        juce::dsp::AudioBlock<float> rightBlock(rightBuffer);
        juce::dsp::ProcessContextReplacing<float> rightContext(rightBlock);
        eqChainRight.process(rightContext);
    }

private:
    enum class FilterType { LowShelf, Peak, HighShelf };

    void initFilter(juce::dsp::IIR::Filter<float>& filter, double sr, float freq, float q, float gainDB, FilterType type)
    {
        float gain = juce::Decibels::decibelsToGain(gainDB);
        switch (type)
        {
            case FilterType::LowShelf:
                filter.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(sr, freq, q, gain);
                break;
            case FilterType::Peak:
                filter.coefficients = juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, freq, q, gain);
                break;
            case FilterType::HighShelf:
                filter.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, freq, q, gain);
                break;
        }
        filter.reset();
    }

    void updateFilter(juce::dsp::IIR::Filter<float>& filter, float sr, float freq, float q, float gainDB, FilterType type)
    {
        float gain = juce::Decibels::decibelsToGain(gainDB);
        switch (type)
        {
            case FilterType::LowShelf:
                filter.coefficients = juce::dsp::IIR::Coefficients<float>::makeLowShelf(sr, freq, q, gain);
                break;
            case FilterType::Peak:
                filter.coefficients = juce::dsp::IIR::Coefficients<float>::makePeakFilter(sr, freq, q, gain);
                break;
            case FilterType::HighShelf:
                filter.coefficients = juce::dsp::IIR::Coefficients<float>::makeHighShelf(sr, freq, q, gain);
                break;
        }
    }

    juce::dsp::ProcessorChain<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Filter<float>
    > eqChainLeft;

    juce::dsp::ProcessorChain<
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Filter<float>,
        juce::dsp::IIR::Filter<float>
    > eqChainRight;
};