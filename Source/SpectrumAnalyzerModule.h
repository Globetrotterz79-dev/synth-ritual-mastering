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

        // 1. Copiar datos al buffer FFT
        for (int i = 0; i < fftSize; ++i)
        {
            if (i < numSamples)
                fftData[i] = channelData[i];
            else
                fftData[i] = 0.0f;
        }

        // 2. Aplicar ventana de Hann
        for (int i = 0; i < fftSize; ++i)
        {
            float windowVal = 0.5f * (1.0f - std::cos(2.0f * juce::MathConstants<float>::pi * (float)i / (float)(fftSize - 1)));
            fftData[i] *= windowVal;
        }

        // 3. Calcular FFT (real to complex)
        fft.performRealOnlyForwardTransform(fftData.data(), true);

        // 4. Calcular magnitudes
        for (int i = 0; i < fftSize / 2; ++i)
        {
            float real = fftData[2 * i];
            float imag = fftData[2 * i + 1];
            float magnitude = std::sqrt(real * real + imag * imag);
            
            // Normalizar
            magnitude /= (float)fftSize;
            
            // Suavizado
            spectrumData[i] = 0.7f * spectrumData[i] + 0.3f * magnitude;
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