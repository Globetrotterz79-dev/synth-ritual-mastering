#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class TapeSaturationComponent : public juce::Component
{
public:
    TapeSaturationComponent()
    {
    }

    ~TapeSaturationComponent() override
    {
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xFF0a0a0a));

        int w = getWidth();
        int h = getHeight();

        // Fondo del panel de carretes
        g.setColour(juce::Colour(0xFF151515));
        g.fillRoundedRectangle(juce::Rectangle<float>(10, 10, w - 20, h - 20), 8.0f);

        // Borde sutil
        g.setColour(juce::Colour(0xFF3a2a1a));
        g.drawRoundedRectangle(juce::Rectangle<float>(10, 10, w - 20, h - 20), 8.0f, 1.0f);

        // Posiciones de los dos carretes
        int reelSize = 100;
        int reelY = (h - reelSize) / 2;
        int leftReelX = w / 4 - reelSize / 2;
        int rightReelX = (3 * w) / 4 - reelSize / 2;

        // Dibujar carrete izquierdo
        drawReel(g, leftReelX, reelY, reelSize);

        // Dibujar carrete derecho
        drawReel(g, rightReelX, reelY, reelSize);

        // Dibujar indicador "FLUX REC" en el centro
        int centerX = w / 2;
        int centerY = h / 2;

        // Fondo del indicador
        g.setColour(juce::Colour(0xFF222222));
        g.fillRoundedRectangle(juce::Rectangle<float>(centerX - 40, centerY - 15, 80, 30), 4.0f);

        // Borde naranja
        g.setColour(juce::Colour(0xFFFF6B00));
        g.drawRoundedRectangle(juce::Rectangle<float>(centerX - 40, centerY - 15, 80, 30), 4.0f, 1.0f);

        // Texto "FLUX REC"
        g.setColour(juce::Colour(0xFFFF6B00));
        g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
        g.drawText("FLUX REC",
                   juce::Rectangle<float>(centerX - 40, centerY - 15, 80, 30),
                   juce::Justification::centred);

        // Línea naranja debajo del indicador (como en la referencia)
        g.setColour(juce::Colour(0xFFFF6B00));
        g.fillRect(juce::Rectangle<float>(centerX - 50, centerY + 25, 100, 2));
    }

private:
    void drawReel(juce::Graphics& g, int x, int y, int size)
    {
        int centerX = x + size / 2;
        int centerY = y + size / 2;
        int radius = size / 2;

        // Círculo exterior naranja
        g.setColour(juce::Colour(0xFFFF6B00));
        g.drawEllipse(juce::Rectangle<float>(x, y, size, size), 2.0f);

        // Círculo interior (hub)
        int hubSize = size / 3;
        int hubX = centerX - hubSize / 2;
        int hubY = centerY - hubSize / 2;
        g.drawEllipse(juce::Rectangle<float>(hubX, hubY, hubSize, hubSize), 2.0f);

        // Cruz central (los 4 radios del carrete)
        g.drawLine(centerX - radius + 10, centerY, centerX + radius - 10, centerY, 2.0f);
        g.drawLine(centerX, centerY - radius + 10, centerX, centerY + radius - 10, 2.0f);

        // Punto central
        g.fillEllipse(juce::Rectangle<float>(centerX - 4, centerY - 4, 8, 8));
    }
};