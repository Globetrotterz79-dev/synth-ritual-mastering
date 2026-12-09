#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class SpectrumAnalyzerModule
{
public:
    SpectrumAnalyzerModule()
        : fftOrder(12),
          fftSize(1 << fftOrder),
          fft(fftSize),
          window(fftSize, juce::dsp::WindowingFunction<float>::blackmanHarris),
          fftData(fftSize * 2, 0.0f),
          spectrumData(fftSize / 2, 0.0f)
    {
    }

    void prepare(double sampleRate, int samplesPerBlock)
    {
        (void)sampleRate;
        (void)samplesPerBlock;
    }

    void process(const juce::AudioBuffer<float>& buffer)
    {
        const float* channelData = buffer.getReadPointer(0);
        int numSamples = buffer.getNumSamples();

        // Copiar datos al buffer FFT (rellenar con ceros si hace falta)
        for (int i = 0; i < fftSize; ++i)
        {
            if (i < numSamples)
                fftData[i] = channelData[i];
            else
                fftData[i] = 0.0f;
        }

        // Aplicar ventana y calcular FFT
        window.multiplyWithWindowingTable(fftData.data(), fftSize);
        fft.performFrequencyOnlyForwardTransform(fftData.data());

        // Procesar magnitudes
        for (int i = 0; i < fftSize / 2; ++i)
        {
            float magnitude = fftData[i];
            // Suavizado para que se vea fluido
            spectrumData[i] = 0.7f * spectrumData[i] + 0.3f * magnitude;
        }
    }

    const std::vector<float>& getSpectrumData() const { return spectrumData; }
    int getFFTSize() const { return fftSize; }

private:
    int fftOrder;
    int fftSize;
    juce::dsp::FFT fft;
    juce::dsp::WindowingFunction<float> window;
    std::vector<float> fftData;
    std::vector<float> spectrumData;
};