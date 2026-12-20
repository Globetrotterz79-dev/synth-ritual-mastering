#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "PluginProcessor.h"

class BusCompressorComponent : public juce::Component, public juce::Timer
{
public:
    BusCompressorComponent(SynthRitualMasteringProcessor& p) : proc(p)
    {
        startTimerHz(30); // 30 FPS para el medidor
    }

    ~BusCompressorComponent() override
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
        if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0) return;

        // Fondo del panel
        g.setColour(juce::Colour(0xFF111111));
        g.fillRoundedRectangle(bounds, 10.0f);
        g.setColour(juce::Colour(0xFF222222));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 10.0f, 1.0f);

        // Título del medidor
        g.setColour(juce::Colour(0xFF888888));
        g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
        g.drawText("GAIN REDUCTION (DB)", bounds.removeFromTop(20.0f), juce::Justification::centred);

        // Área del medidor
        auto meterArea = bounds.reduced(20.0f, 10.0f);
        float meterHeight = 20.0f;
        auto meterBounds = juce::Rectangle<float>(
            meterArea.getX(),
            meterArea.getY() + (meterArea.getHeight() - meterHeight) / 2.0f,
            meterArea.getWidth(),
            meterHeight
        );

        // 1. FONDO VACÍO (barra oscura de fondo)
        g.setColour(juce::Colour(0xFF1a1a1a));
        g.fillRoundedRectangle(meterBounds, 4.0f);

        // 2. LEER VALOR DE COMPRESIÓN (viene negativo, ej: -6.0 dB)
        float currentGR = proc.gainReductionDB.load();
        currentGR = juce::jlimit(-20.0f, 0.0f, currentGR);
        float grMagnitude = std::abs(currentGR); // Convertimos a positivo: -6 → 6

        // 3. CALCULAR ANCHO DE LA BARRA VERDE (0 dB = 0%, 20 dB = 100%)
        float fillRatio = juce::jlimit(0.0f, 1.0f, grMagnitude / 20.0f);
        float barWidth = meterBounds.getWidth() * fillRatio;

        // 4. DIBUJAR BARRA VERDE DESDE LA DERECHA HACIA LA IZQUIERDA
        if (barWidth > 1.0f)
        {
            g.setColour(juce::Colour(0xFF2EC4B6)); // Color Teal/Verde
            float barX = meterBounds.getRight() - barWidth; // Empieza en la derecha
            g.fillRoundedRectangle(
                barX,
                meterBounds.getY(),
                barWidth,
                meterBounds.getHeight(),
                4.0f
            );
        }

        // 5. MARCAS DE ESCALA (0 dB a la derecha, -20 dB a la izquierda)
        g.setColour(juce::Colour(0xFF444444));
        g.setFont(juce::Font(juce::FontOptions(8.0f)));
        for (int db = 0; db >= -20; db -= 4)
        {
            // Mapear: 0 dB = derecha, -20 dB = izquierda
            float x = meterBounds.getRight() - meterBounds.getWidth() * ((float)std::abs(db) / 20.0f);
            g.drawLine(x, meterBounds.getBottom() + 2.0f, x, meterBounds.getBottom() + 6.0f, 1.0f);
            g.drawText(juce::String(db), juce::Rectangle<float>(x - 10.0f, meterBounds.getBottom() + 6.0f, 20.0f, 12.0f), juce::Justification::centred);
        }

        // 6. DISPLAY DIGITAL
        auto displayArea = bounds.removeFromBottom(30.0f);
        g.setColour(juce::Colour(0xFF000000));
        g.fillRoundedRectangle(displayArea.reduced(40.0f, 5.0f), 6.0f);

        g.setColour(juce::Colour(0xFF2EC4B6));
        g.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));
        juce::String grText = juce::String(currentGR, 1) + " dB GR";
        g.drawText(grText, displayArea, juce::Justification::centred);
    }

private:
    SynthRitualMasteringProcessor& proc;
};