#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>

class SpectrumAnalyzerModule
{
public:
    SpectrumAnalyzerModule()
        : fftOrder(11), // 2048 samples (equilibrio perfecto entre resolución y velocidad)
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

        // 1. Rellenar el buffer de la FFT correctamente (entrelazado Real/Imaginario)
        for (int i = 0; i < fftSize; ++i)
        {
            float sample = (i < numSamples) ? channelData[i] : 0.0f;
            
            // Aplicar ventana de Hann manualmente para evitar cortes bruscos (efecto Voxengo)
            float windowVal = 0.5f * (1.0f - std::cos(2.0f * juce::MathConstants<float>::pi * (float)i / (float)(fftSize - 1)));
            
            fftData[2 * i] = sample * windowVal;      // Parte Real (Audio)
            fftData[2 * i + 1] = 0.0f;                // Parte Imaginaria (Cero)
        }

        // 2. Calcular la FFT
        fft.performFrequencyOnlyForwardTransform(fftData.data());

        // 3. Extraer magnitudes y suavizar
        for (int i = 0; i < fftSize / 2; ++i)
        {
            float magnitude = fftData[i]; 
            
            // Normalizar (la FFT de JUCE escala por el tamaño)
            magnitude /= (float)fftSize; 
            
            // Amplificar un poco para que se vea bien en la UI
            magnitude *= 4.0f; 

            // Suavizado (ataque rápido, caída lenta)
            spectrumData[i] = 0.6f * spectrumData[i] + 0.4f * magnitude;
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