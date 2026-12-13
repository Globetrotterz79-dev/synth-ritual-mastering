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

        // Copiar audio REAL (sin entrelazar) + ventana de Hann
        for (int i = 0; i < fftSize; ++i)
        {
            float sample = (i < numSamples) ? channelData[i] : 0.0f;
            float w = 0.5f * (1.0f - std::cos(2.0f * juce::MathConstants<float>::pi
                          * (float)i / (float)(fftSize - 1)));
            fftData[i] = sample * w;
        }

        // FFT (produce magnitudes directas)
        fft.performFrequencyOnlyForwardTransform(fftData.data());

        // Suavizado temporal
        for (int i = 0; i < fftSize / 2; ++i)
            spectrumData[i] = 0.7f * spectrumData[i] + 0.3f * fftData[i];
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