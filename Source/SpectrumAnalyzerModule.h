#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class SpectrumAnalyzerModule
{
public:
    SpectrumAnalyzerModule() 
        : fftOrder(11), 
          fftSize(1 << fftOrder), 
          fft(fftSize), 
          fftData(fftSize * 2, 0.0f), 
          spectrumData(fftSize / 2, 0.0f),
          sampleRate(44100.0)
    {
    }

    void prepare(double sr, int samplesPerBlock)
    {
        (void)samplesPerBlock;
        sampleRate = sr;
    }

    void process(const juce::AudioBuffer<float>& buffer)
    {
        const float* channelData = buffer.getReadPointer(0);
        int numSamples = buffer.getNumSamples();

        // 1. Copiar audio al buffer de la FFT
        for (int i = 0; i < fftSize; ++i)
        {
            if (i < numSamples)
                fftData[i] = channelData[i];
            else
                fftData[i] = 0.0f;
        }

        // 2. Aplicar ventana de Hann (suaviza los bordes para evitar artefactos)
        for (int i = 0; i < fftSize; ++i)
        {
            float multiplier = 0.5f * (1.0f - std::cos(2.0f * juce::MathConstants<float>::pi * (float)i / (float)(fftSize - 1)));
            fftData[i] *= multiplier;
        }

        // 3. Calcular FFT
        fft.performFrequencyOnlyForwardTransform(fftData.data());

        // 4. Suavizar datos para la UI
        for (int i = 0; i < fftSize / 2; ++i)
        {
            float magnitude = fftData[i];
            spectrumData[i] = 0.8f * spectrumData[i] + 0.2f * magnitude;
        }
    }

    const std::vector<float>& getSpectrumData() const { return spectrumData; }
    int getFFTSize() const { return fftSize; }
    double getSampleRate() const { return sampleRate; }

private:
    int fftOrder;
    int fftSize;
    juce::dsp::FFT fft;
    std::vector<float> fftData;
    std::vector<float> spectrumData;
    double sampleRate;
};