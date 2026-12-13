#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "SpectrumAnalyzerModule.h"

class SpectrumAnalyzerComponent : public juce::Component, public juce::Timer
{
public:
    SpectrumAnalyzerComponent(SpectrumAnalyzerModule& analyzer) 
        : spectrumAnalyzer(analyzer)
    {
        startTimerHz(60);
        smoothedData.resize(1024, -90.0f);
        peakData.resize(1024, -90.0f);
    }

    ~SpectrumAnalyzerComponent() override
    {
        stopTimer();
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

        // Fondo
        g.setColour(juce::Colour(0xFF0a0a0a));
        g.fillRect(bounds);

        const auto& spectrumData = spectrumAnalyzer.getSpectrumData();
        int fftSize = spectrumAnalyzer.getFFTSize();
        float sampleRate = (float)spectrumAnalyzer.getSampleRate();
        
        if (spectrumData.empty() || fftSize == 0)
            return;

        // Márgenes
        float leftMargin = 40.0f;
        float rightMargin = 10.0f;
        float topMargin = 10.0f;
        float bottomMargin = 20.0f;

        float graphWidth = bounds.getWidth() - leftMargin - rightMargin;
        float graphHeight = bounds.getHeight() - topMargin - bottomMargin;

        // Rango dB
        float minDB = -90.0f;
        float maxDB = 0.0f;

        // Configuración de frecuencias
        float minFreq = 20.0f;
        float maxFreq = 20000.0f;
        float nyquist = sampleRate / 2.0f;
        float binResolution = nyquist / (float)(fftSize / 2);

        int numPoints = 1024;

        // Actualizar datos suavizados
        for (int i = 0; i < numPoints; ++i)
        {
            // Mapeo logarítmico de la posición X a la frecuencia
            float normalizedX = (float)i / (float)(numPoints - 1);
            float targetFreq = minFreq * std::pow(maxFreq / minFreq, normalizedX);
            
            // Mapear frecuencia a índice de bin del FFT
            int binIndex = (int)(targetFreq / binResolution);
            binIndex = juce::jlimit(0, fftSize / 2 - 1, binIndex);

            float magnitude = spectrumData[binIndex];
            float db = juce::Decibels::gainToDecibels(magnitude, -90.0f);
            db = juce::jlimit(minDB, maxDB, db);

            // Suavizado: attack rápido, release lento
            if (db > smoothedData[i])
                smoothedData[i] += 0.4f * (db - smoothedData[i]); 
            else
                smoothedData[i] += 0.05f * (db - smoothedData[i]); 

            // Peak hold
            if (db > peakData[i])
                peakData[i] = db;
            else
                peakData[i] -= 0.2f; 
            peakData[i] = juce::jmax(minDB, peakData[i]);
        }

        // Dibujar cuadrícula
        drawGrid(g, bounds, leftMargin, rightMargin, topMargin, bottomMargin, 
                 graphWidth, graphHeight, minDB, maxDB, minFreq, maxFreq);

        // Dibujar curva suavizada
        juce::Path filledPath;
        juce::Path linePath;

        for (int i = 0; i < numPoints; ++i)
        {
            float x = leftMargin + (graphWidth * i / (numPoints - 1));
            float normalizedY = (smoothedData[i] - minDB) / (maxDB - minDB);
            float y = topMargin + graphHeight * (1.0f - normalizedY);

            if (i == 0)
            {
                filledPath.startNewSubPath(x, y);
                linePath.startNewSubPath(x, y);
            }
            else
            {
                filledPath.lineTo(x, y);
                linePath.lineTo(x, y);
            }
        }

        // Cerrar path relleno
        filledPath.lineTo(leftMargin + graphWidth, topMargin + graphHeight);
        filledPath.lineTo(leftMargin, topMargin + graphHeight);
        filledPath.closeSubPath();

        // Relleno amarillo
        g.setColour(juce::Colour(0x40FFD700));
        g.fillPath(filledPath);

        // Línea amarilla brillante
        g.setColour(juce::Colour(0xFFFFD700));
        g.strokePath(linePath, juce::PathStrokeType(2.0f));

        // Dibujar peak hold
        juce::Path peakPath;
        for (int i = 0; i < numPoints; ++i)
        {
            float x = leftMargin + (graphWidth * i / (numPoints - 1));
            float normalizedY = (peakData[i] - minDB) / (maxDB - minDB);
            float y = topMargin + graphHeight * (1.0f - normalizedY);

            if (i == 0)
                peakPath.startNewSubPath(x, y);
            else
                peakPath.lineTo(x, y);
        }
        g.setColour(juce::Colour(0x80FFD700));
        g.strokePath(peakPath, juce::PathStrokeType(1.0f));
    }

private:
    SpectrumAnalyzerModule& spectrumAnalyzer;
    std::vector<float> smoothedData;
    std::vector<float> peakData;

    void drawGrid(juce::Graphics& g, juce::Rectangle<float> bounds,
                  float leftMargin, float rightMargin, float topMargin, float bottomMargin,
                  float graphWidth, float graphHeight, float minDB, float maxDB,
                  float minFreq, float maxFreq)
    {
        g.setColour(juce::Colour(0xFF222222));
        g.setFont(juce::Font(juce::FontOptions(9.0f)));

        // Líneas verticales (frecuencias)
        float freqMarkers[] = { 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000 };
        juce::String freqLabels[] = { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };
        
        for (int i = 0; i < 10; ++i)
        {
            // Mapeo logarítmico inverso para dibujar la línea en X
            float normalizedFreq = std::log(freqMarkers[i] / minFreq) / std::log(maxFreq / minFreq);
            float x = leftMargin + graphWidth * normalizedFreq;
            
            g.drawLine(x, topMargin, x, topMargin + graphHeight, 1.0f);
            
            g.setColour(juce::Colour(0xFF666666));
            g.drawText(freqLabels[i], 
                      juce::Rectangle<float>(x - 10, topMargin + graphHeight + 2, 20, bottomMargin),
                      juce::Justification::centredTop);
            g.setColour(juce::Colour(0xFF222222));
        }

        // Líneas horizontales (dB)
        float dbMarkers[] = { 0, -10, -20, -30, -40, -50, -60, -70, -80, -90 };
        for (float db : dbMarkers)
        {
            float normalizedY = (db - minDB) / (maxDB - minDB);
            float y = topMargin + graphHeight * (1.0f - normalizedY);
            
            g.drawLine(leftMargin, y, leftMargin + graphWidth, y, 1.0f);
            
            g.setColour(juce::Colour(0xFF666666));
            g.drawText(juce::String((int)db),
                      juce::Rectangle<float>(0, y - 5, leftMargin - 2, 10),
                      juce::Justification::centredRight);
            g.setColour(juce::Colour(0xFF222222));
        }
    }
};