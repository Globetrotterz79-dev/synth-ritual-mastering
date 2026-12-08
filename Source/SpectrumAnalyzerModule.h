#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class SpectrumAnalyzerModule
{
public:
    SpectrumAnalyzerModule() : fftOrder(11), fft(1 << fftOrder), window(1 << fftOrder, juce::dsp::WindowingFunction<float>::blackmanHarris)
    {
        fftData.assign(2 << fftOrder, 0.0f);
    }

    void prepare(double sampleRate, int samplesPerBlock)
    {
        // No necesita preparación compleja, el FFT se configura en el constructor
    }

    // Llamamos a esto al final del processBlock
    void process(const juce::AudioBuffer<float>& buffer)
    {
        // Tomamos solo el canal izquierdo para el análisis (es suficiente para el espectro)
        const float* channelData = buffer.getReadPointer(0);
        int numSamples = buffer.getNumSamples();
        int fftSize = 1 << fftOrder;

        // Copiamos los datos al buffer del FFT
        for (int i = 0; i < fftSize; ++i)
        {
            if (i < numSamples)
                fftData[i] = channelData[i];
            else
                fftData[i] = 0.0f;
        }

        // Aplicamos la ventana y hacemos la FFT
        window.multiplyWithWindowingTable(fftData.data(), fftSize);
        fft.performFrequencyOnlyForwardTransform(fftData.data());

        // Normalizamos los datos para que sean fáciles de dibujar (0.0 a 1.0 aprox)
        for (int i = 0; i < fftSize / 2; ++i)
        {
            // Escala logarítmica simple para visualización
            float magnitude = fftData[i] / (float)fftSize;
            // Suavizado básico
            spectrumData[i] = 0.8f * spectrumData[i] + 0.2f * magnitude; 
        }
    }

    // Método para que la UI lea los datos
    const std::vector<float>& getSpectrumData() const { return spectrumData; }
    int getFFTSize() const { return 1 << fftOrder; }

private:
    int fftOrder;
    juce::dsp::FFT fft;
    juce::dsp::WindowingFunction<float> window;
    std::vector<float> fftData;
    std::vector<float> spectrumData = std::vector<float>(1 << 10, 0.0f); // Tamaño fijo para la UI
};