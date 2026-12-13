#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "SpectrumAnalyzerModule.h"

class SpectrumAnalyzerComponent : public juce::Component, public juce::Timer
{
public:
    SpectrumAnalyzerComponent(SpectrumAnalyzerModule& analyzer) : spectrumAnalyzer(analyzer)
    {
        startTimerHz(60);
    }

    ~SpectrumAnalyzerComponent() override { stopTimer(); }
    void timerCallback() override { repaint(); }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0)
            return;

        g.setColour(juce::Colour(0xFF0a0a0a));
        g.fillRect(bounds);

        const auto& data = spectrumAnalyzer.getSpectrumData();
        int fftSize = spectrumAnalyzer.getFFTSize();
        int numBins = fftSize / 2;
        if (data.empty() || numBins == 0)
            return;

        float sr = (float)spectrumAnalyzer.getSampleRate();
        float binRes = (sr * 0.5f) / (float)numBins;

        float leftMargin = 45.0f, rightMargin = 10.0f, topMargin = 5.0f, bottomMargin = 15.0f;
        float gw = bounds.getWidth() - leftMargin - rightMargin;
        float gh = bounds.getHeight() - topMargin - bottomMargin;

        float minF = 20.0f, maxF = 20000.0f;
        float minLog = std::log10(minF), maxLog = std::log10(maxF);
        float minDB = -90.0f, maxDB = 0.0f;

        // >>> LA "PERILLA" DE ALTURA: sube o baja este número para ajustar la curva <<<
        float visualGain = 60.0f;

        // Algoritmo tipo Voxengo: maximo de bins por columna
        int numCols = (int)gw;
        if (numCols < 2) return;
        std::vector<float> colDb(numCols, minDB);

        for (int i = 1; i < numBins; ++i)
        {
            float f = (float)i * binRes;
            if (f < minF || f > maxF) continue;
            int col = (int)((std::log10(f) - minLog) / (maxLog - minLog) * gw);
            col = juce::jlimit(0, numCols - 1, col);
            float db = juce::Decibels::gainToDecibels(data[i], -120.0f) + visualGain;
            db = juce::jlimit(minDB, maxDB, db);
            if (db > colDb[col]) colDb[col] = db;
        }

        // Rellenar columnas vacias con la ultima medida (evita huecos)
        float last = minDB;
        for (int c = 0; c < numCols; ++c)
        {
            if (colDb[c] <= minDB) colDb[c] = last;
            else last = colDb[c];
        }

        drawGrid(g, leftMargin, topMargin, bottomMargin, gw, gh, minDB, maxDB, minF, maxLog, maxF);

        juce::Path fill, line;
        for (int c = 0; c < numCols; ++c)
        {
            float x = leftMargin + (float)c;
            float ny = (colDb[c] - minDB) / (maxDB - minDB);
            float y = topMargin + gh * (1.0f - ny);
            if (c == 0) { fill.startNewSubPath(x, y); line.startNewSubPath(x, y); }
            else { fill.lineTo(x, y); line.lineTo(x, y); }
        }
        fill.lineTo(leftMargin + gw, topMargin + gh);
        fill.lineTo(leftMargin, topMargin + gh);
        fill.closeSubPath();

        g.setColour(juce::Colour(0x40FFD700));
        g.fillPath(fill);
        g.setColour(juce::Colour(0xFFFFD700));
        g.strokePath(line, juce::PathStrokeType(1.5f));
    }

private:
    SpectrumAnalyzerModule& spectrumAnalyzer;

    void drawGrid(juce::Graphics& g, float leftMargin, float topMargin, float bottomMargin,
                  float gw, float gh, float minDB, float maxDB, float minF, float minLog, float maxF)
    {
        float maxLog = std::log10(maxF);
        g.setColour(juce::Colour(0xFF222222));
        g.setFont(juce::Font(juce::FontOptions(8.0f)));

        float freqMarkers[] = { 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000 };
        juce::String freqLabels[] = { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };
        for (int i = 0; i < 10; ++i)
        {
            float x = leftMargin + (std::log10(freqMarkers[i]) - minLog) / (maxLog - minLog) * gw;
            g.drawLine(x, topMargin, x, topMargin + gh, 0.5f);
            g.setColour(juce::Colour(0xFF666666));
            g.drawText(freqLabels[i], juce::Rectangle<float>(x - 10, topMargin + gh + 1, 20, bottomMargin),
                       juce::Justification::centredTop);
            g.setColour(juce::Colour(0xFF222222));
        }

        float dbMarkers[] = { 0, -30, -60, -90 };
        for (float db : dbMarkers)
        {
            float y = topMargin + gh * (1.0f - (db - minDB) / (maxDB - minDB));
            g.drawLine(leftMargin, y, leftMargin + gw, y, 0.5f);
            g.setColour(juce::Colour(0xFF666666));
            g.drawText(juce::String((int)db), juce::Rectangle<float>(2, y - 4, leftMargin - 4, 8),
                       juce::Justification::centredRight);
            g.setColour(juce::Colour(0xFF222222));
        }
    }
};