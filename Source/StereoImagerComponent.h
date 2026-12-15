#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class StereoImagerComponent : public juce::Component
{
public:
    StereoImagerComponent()
    {
        // Inicialización básica
    }

    ~StereoImagerComponent() override
    {
    }

    void paint(juce::Graphics& g) override
    {
        // Fondo general del componente (transparente o negro)
        g.fillAll(juce::Colour(0xFF0a0a0a));

        // Dimensiones para las 3 tarjetas
        int numCards = 3;
        int cardSpacing = 20;
        int totalWidth = getWidth();
        int cardWidth = (totalWidth - (cardSpacing * (numCards + 1))) / numCards;
        int cardHeight = 180;
        int startY = 20;

        juce::String titles[] = { 
            "BAND 1: SUB/BASS (<250 HZ)", 
            "BAND 2: MID BODY (250HZ - 4KHZ)", 
            "BAND 3: HIGH AIR (>4 KHZ)" 
        };

        for (int i = 0; i < numCards; ++i)
        {
            int x = cardSpacing + i * (cardWidth + cardSpacing);
            int y = startY;

            // Dibujar el fondo de la tarjeta (gris muy oscuro)
            g.setColour(juce::Colour(0xFF151515));
            g.fillRoundedRectangle(juce::Rectangle<float>(x, y, cardWidth, cardHeight), 8.0f);

            // Dibujar el borde de la tarjeta (morado sutil, como en la referencia)
            g.setColour(juce::Colour(0xFF3a2a4a));
            g.drawRoundedRectangle(juce::Rectangle<float>(x, y, cardWidth, cardHeight), 8.0f, 1.0f);

            // Dibujar el título
            g.setColour(juce::Colour(0xFF888888));
            g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
            g.drawText(titles[i], 
                       juce::Rectangle<float>(x, y - 20, cardWidth, 20), 
                       juce::Justification::centred);
        }
    }

    void resized() override
    {
        // Aquí posicionaremos los sliders y visualizadores en los siguientes pasos
    }

private:
    // Aquí añadiremos los sliders, labels y el visualizador en los siguientes pasos
};