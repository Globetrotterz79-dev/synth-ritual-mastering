#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "SpectrumAnalyzerModule.h"
#include <algorithm>
#include <cmath>
#include <vector>

class SpectrumAnalyzerComponent : public juce::Component, public juce::Timer
{
public:
    explicit SpectrumAnalyzerComponent(SpectrumAnalyzerModule& analyzer)
        : spectrumAnalyzer(analyzer)
    {
        setOpaque(true);
        startTimerHz(refreshHz);
    }

    ~SpectrumAnalyzerComponent() override
    {
        stopTimer();
    }

    void timerCallback() override
    {
        spectrumAnalyzer.updateSpectrum(static_cast<float>(refreshHz));
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        const auto bounds = getLocalBounds().toFloat();
        if (bounds.getWidth() <= 40.0f || bounds.getHeight() <= 30.0f)
            return;

        g.fillAll(juce::Colour(0xFF0A0A0A));

        constexpr float leftMargin   = 30.0f;
        constexpr float rightMargin  = 35.0f;
        constexpr float topMargin    = 6.0f;
        constexpr float bottomMargin = 16.0f;

        const float gw = bounds.getWidth() - leftMargin - rightMargin;
        const float gh = bounds.getHeight() - topMargin - bottomMargin;
        if (gw < 4.0f || gh < 4.0f)
            return;

        constexpr float minF = 20.0f;
        constexpr float maxF = 20000.0f;
        constexpr float freqRatio = maxF / minF;
        constexpr float minDB = -90.0f;
        constexpr float maxDB = 0.0f;

        drawGrid(g, leftMargin, topMargin, bottomMargin, gw, gh, minDB, maxDB, minF, maxF);

        const auto& data = spectrumAnalyzer.getSpectrumData();
        const int fftSize = spectrumAnalyzer.getFFTSize();
        const int numBins = fftSize / 2;
        if (data.empty() || numBins <= 1)
            return;

        const float sr = static_cast<float>(spectrumAnalyzer.getSampleRate());
        if (sr <= 0.0f)
            return;

        const float binRes = sr / static_cast<float>(fftSize);

        const int numPoints = juce::jlimit(2, 2000, static_cast<int>(std::round(gw * 0.5f)));
        pointDb.resize(static_cast<size_t>(numPoints));
        smoothedDb.resize(static_cast<size_t>(numPoints));

        for (int p = 0; p < numPoints; ++p)
        {
            const float t     = static_cast<float>(p) / static_cast<float>(numPoints - 1);
            const float tLow  = (p == 0) ? 0.0f : (static_cast<float>(p) - 0.5f) / static_cast<float>(numPoints - 1);
            const float tHigh = (p == numPoints - 1) ? 1.0f : (static_cast<float>(p) + 0.5f) / static_cast<float>(numPoints - 1);

            const float fCenter = minF * std::pow(freqRatio, t);
            const float fLow    = minF * std::pow(freqRatio, tLow);
            const float fHigh   = minF * std::pow(freqRatio, tHigh);

            const float bCenter = fCenter / binRes;
            const float bLow    = fLow / binRes;
            const float bHigh   = fHigh / binRes;

            const int binStart = juce::jlimit(1, numBins - 1, static_cast<int>(std::ceil(bLow)));
            const int binEnd   = juce::jlimit(0, numBins - 1, static_cast<int>(std::floor(bHigh)));

            float mag = 0.0f;
            if (binEnd >= binStart)
            {
                for (int k = binStart; k <= binEnd; ++k)
                    mag = std::max(mag, data[static_cast<size_t>(k)]);
            }
            else
            {
                const float bClamped = juce::jlimit(1.0f, static_cast<float>(numBins - 1), bCenter);
                const int k0 = static_cast<int>(std::floor(bClamped));
                const int k1 = juce::jmin(k0 + 1, numBins - 1);
                const float frac = bClamped - static_cast<float>(k0);
                const float mu = 0.5f * (1.0f - std::cos(frac * juce::MathConstants<float>::pi));
                mag = data[static_cast<size_t>(k0)] + mu * (data[static_cast<size_t>(k1)] - data[static_cast<size_t>(k0)]);
            }

            float db = juce::Decibels::gainToDecibels(mag, minDB);
            pointDb[static_cast<size_t>(p)] = juce::jlimit(minDB, maxDB, db);
        }

        smoothedDb[0] = pointDb[0];
        smoothedDb[static_cast<size_t>(numPoints - 1)] = pointDb[static_cast<size_t>(numPoints - 1)];
        for (int p = 1; p < numPoints - 1; ++p)
        {
            smoothedDb[static_cast<size_t>(p)] =
                0.25f * pointDb[static_cast<size_t>(p - 1)]
                + 0.50f * pointDb[static_cast<size_t>(p)]
                + 0.25f * pointDb[static_cast<size_t>(p + 1)];
        }

        auto getPoint = [&](int idx) -> juce::Point<float>
        {
            const float t = static_cast<float>(idx) / static_cast<float>(numPoints - 1);
            const float x = leftMargin + t * gw;
            const float ny = juce::jlimit(0.0f, 1.0f, (smoothedDb[static_cast<size_t>(idx)] - minDB) / (maxDB - minDB));
            const float y = topMargin + gh * (1.0f - ny);
            return { x, y };
        };

        juce::Path fill, line;
        const auto p0 = getPoint(0);
        line.startNewSubPath(p0);
        fill.startNewSubPath(leftMargin, topMargin + gh);
        fill.lineTo(p0);

        for (int p = 1; p < numPoints - 1; ++p)
        {
            const auto pi = getPoint(p);
            const auto pNext = getPoint(p + 1);
            const auto mid = (pi + pNext) * 0.5f;
            line.quadraticTo(pi, mid);
            fill.quadraticTo(pi, mid);
        }

        const auto pLast = getPoint(numPoints - 1);
        line.lineTo(pLast);
        fill.lineTo(pLast);
        fill.lineTo(leftMargin + gw, topMargin + gh);
        fill.closeSubPath();

        {
            juce::Graphics::ScopedSaveState clipState(g);
            g.reduceClipRegion(juce::Rectangle<int>(
                static_cast<int>(std::floor(leftMargin)),
                static_cast<int>(std::floor(topMargin)),
                static_cast<int>(std::ceil(gw)) + 1,
                static_cast<int>(std::ceil(gh)) + 1));

            juce::ColourGradient fillGradient(
                juce::Colour(0x66FFD700), 0.0f, topMargin,
                juce::Colour(0x10FFD700), 0.0f, topMargin + gh,
                false);
            g.setGradientFill(fillGradient);
            g.fillPath(fill);

            g.setColour(juce::Colour(0xFFFFD700));
            g.strokePath(line, juce::PathStrokeType(1.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        }
    }

private:
    static constexpr int refreshHz = 60;

    SpectrumAnalyzerModule& spectrumAnalyzer;
    std::vector<float> pointDb;
    std::vector<float> smoothedDb;

    void drawGrid(juce::Graphics& g,
                  float leftMargin, float topMargin, float bottomMargin,
                  float gw, float gh,
                  float minDB, float maxDB,
                  float minF, float maxF) const
    {
        const float minLog = std::log10(minF);
        const float maxLog = std::log10(maxF);
        g.setFont(juce::Font(juce::FontOptions(9.0f)));

        constexpr float freqMarkers[] = { 20.0f, 50.0f, 100.0f, 200.0f, 500.0f, 1000.0f, 2000.0f, 5000.0f, 10000.0f, 20000.0f };
        const char* freqLabels[]      = { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };

        for (int i = 0; i < 10; ++i)
        {
            const float x = leftMargin + ((std::log10(freqMarkers[i]) - minLog) / (maxLog - minLog)) * gw;
            g.setColour(juce::Colour(0xFF222222));
            g.drawLine(x, topMargin, x, topMargin + gh, 0.5f);

            g.setColour(juce::Colour(0xFF666666));
            g.drawText(freqLabels[i],
                       juce::Rectangle<float>(x - 14.0f, topMargin + gh + 2.0f, 28.0f, bottomMargin - 2.0f),
                       juce::Justification::centredTop);
        }

        constexpr float dbMarkers[] = { 0.0f, -30.0f, -60.0f, -90.0f };
        for (float db : dbMarkers)
        {
            const float y = topMargin + gh * (1.0f - (db - minDB) / (maxDB - minDB));
            g.setColour(juce::Colour(0xFF222222));
            g.drawLine(leftMargin, y, leftMargin + gw, y, 0.5f);

            g.setColour(juce::Colour(0xFF666666));
            // Texto lado izquierdo
            g.drawText(juce::String(static_cast<int>(db)),
                       juce::Rectangle<float>(2.0f, y - 6.0f, leftMargin - 5.0f, 12.0f),
                       juce::Justification::centredRight);
            // Texto lado derecho
            g.drawText(juce::String(static_cast<int>(db)),
                       juce::Rectangle<float>(leftMargin + gw + 2.0f, y - 6.0f, rightMargin - 4.0f, 12.0f),
                       juce::Justification::centredLeft);
        }
    }
};