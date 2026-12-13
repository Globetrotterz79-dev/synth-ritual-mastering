#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "SpectrumAnalyzerModule.h"

class SpectrumAnalyzerComponent : public juce::Component, public juce::Timer
{
public:
    SpectrumAnalyzerComponent(SpectrumAnalyzerModule& analyzer) : spectrumAnalyzer(analyzer)
    {
        startTimerHz(60); // 60 FPS para fluidez
        peakHoldData.resize(512, 0.0f);
    }

    ~SpectrumAnalyzerComponent() override
    {
        stopTimer();
        stopTimerAsync();
    }

    void timerCallback() override
    {
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0)
            return;

        // Fondo oscuro
        g.setColour(juce::Colour(0xFF0a0a0a));
        g.fillRect(bounds);

        const auto& spectrumData = spectrumAnalyzer.getSpectrumData();
        int fftSize = spectrumAnalyzer.getFFTSize();
        int numBins = fftSize / 2;

        if (spectrumData.empty() || numBins == 0)
            return;

        // Márgenes
        float leftMargin = 40.0f;  // Para eje Y (dB)
        float rightMargin = 30.0f; // Para medidor de picos
        float topMargin = 10.0f;
        float bottomMargin = 20.0f; // Para eje X (frecuencias)

        float graphWidth = bounds.getWidth() - leftMargin - rightMargin;
        float graphHeight = bounds.getHeight() - topMargin - bottomMargin;

        // Dibujar cuadrícula
        drawGrid(g, bounds, leftMargin, rightMargin, topMargin, bottomMargin, graphWidth, graphHeight);

        // Dibujar curva del espectro (amarillo chillón)
        juce::Path spectrumPath;
        juce::Path shadowPath;

        float minDB = -96.0f;
        float maxDB = 0.0f;

        for (int i = 0; i < numBins; ++i)
        {
            float freq = (float)i * 44100.0f / (float)fftSize;
            float magnitude = spectrumData[i];

            // Convertir a dB
            float db = juce::Decibels::gainToDecibels(magnitude, minDB);
            db = juce::jlimit(minDB, maxDB, db);

            // Mapear a coordenadas Y (invertido: 0 dB arriba, -96 dB abajo)
            float normalizedY = (db - minDB) / (maxDB - minDB);
            float y = topMargin + graphHeight * (1.0f - normalizedY);

            // Mapear a coordenadas X (escala logarítmica)
            float x = leftMargin + freqToX(freq, graphWidth, leftMargin);

            if (i == 0)
            {
                spectrumPath.startNewSubPath(x, y);
                shadowPath.startNewSubPath(x, y);
            }
            else
            {
                spectrumPath.lineTo(x, y);
                shadowPath.lineTo(x, y);
            }

            // Actualizar peak hold
            if (magnitude > peakHoldData[i])
            {
                peakHoldData[i] = magnitude;
            }
            else
            {
                peakHoldData[i] *= 0.95f; // Decay lento
            }
        }

        // Cerrar paths al fondo
        spectrumPath.lineTo(leftMargin + graphWidth, topMargin + graphHeight);
        spectrumPath.lineTo(leftMargin, topMargin + graphHeight);
        spectrumPath.closeSubPath();

        shadowPath.lineTo(leftMargin + graphWidth, topMargin + graphHeight);
        shadowPath.lineTo(leftMargin, topMargin + graphHeight);
        shadowPath.closeSubPath();

        // Dibujar sombra (amarillo oscuro semi-transparente)
        g.setColour(juce::Colour(0x40FFD700)); // Amarillo con 25% opacidad
        g.fillPath(shadowPath);

        // Dibujar curva principal (amarillo chillón)
        g.setColour(juce::Colour(0xFFFFD700)); // Amarillo brillante
        g.strokePath(spectrumPath, juce::PathStrokeType(2.0f));

        // Dibujar medidor de picos vertical a la derecha
        drawPeakMeter(g, bounds, leftMargin, rightMargin, topMargin, bottomMargin, graphWidth, graphHeight, numBins, fftSize);
    }

private:
    SpectrumAnalyzerModule& spectrumAnalyzer;
    std::vector<float> peakHoldData;

    float freqToX(float freq, float graphWidth, float leftMargin) const
    {
        // Escala logarítmica: 20 Hz a 20 kHz
        float minFreq = 20.0f;
        float maxFreq = 20000.0f;
        float minLog = std::log10(minFreq);
        float maxLog = std::log10(maxFreq);
        float freqLog = std::log10(juce::jlimit(minFreq, maxFreq, freq));
        float normalized = (freqLog - minLog) / (maxLog - minLog);
        return normalized * graphWidth;
    }

    void drawGrid(juce::Graphics& g, juce::Rectangle<float> bounds,
                  float leftMargin, float rightMargin, float topMargin, float bottomMargin,
                  float graphWidth, float graphHeight)
    {
        g.setColour(juce::Colour(0xFF222222));

        // Líneas verticales (frecuencias)
        float freqMarkers[] = { 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000 };
        for (float freq : freqMarkers)
        {
            float x = leftMargin + freqToX(freq, graphWidth, leftMargin);
            g.drawLine(x, topMargin, x, topMargin + graphHeight, 1.0f);
        }

        // Líneas horizontales (dB)
        float dbMarkers[] = { 0, -12, -24, -36, -48, -60, -72, -84, -96 };
        for (float db : dbMarkers)
        {
            float normalizedY = (db - (-96.0f)) / (0.0f - (-96.0f));
            float y = topMargin + graphHeight * (1.0f - normalizedY);
            g.drawLine(leftMargin, y, leftMargin + graphWidth, y, 1.0f);
        }
    }

    void drawPeakMeter(juce::Graphics& g, juce::Rectangle<float> bounds,
                       float leftMargin, float rightMargin, float topMargin, float bottomMargin,
                       float graphWidth, float graphHeight, int numBins, int fftSize)
    {
        float meterX = leftMargin + graphWidth + 10.0f;
        float meterWidth = rightMargin - 10.0f;

        // Dibujar barras de picos
        int numBars = 32;
        float barHeight = graphHeight / numBars;

        for (int i = 0; i < numBars; ++i)
        {
            int binIndex = (i * numBins) / numBars;
            float magnitude = peakHoldData[binIndex];
            float db = juce::Decibels::gainToDecibels(magnitude, -96.0f);
            float normalizedY = (db - (-96.0f)) / (0.0f - (-96.0f));
            float barY = topMargin + graphHeight * (1.0f - normalizedY);
            float barH = topMargin + graphHeight - barY;

            g.setColour(juce::Colour(0xFFFFD700));
            g.fillRect(meterX, barY, meterWidth, barH);
        }
    }
};