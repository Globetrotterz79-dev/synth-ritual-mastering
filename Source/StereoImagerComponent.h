#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

class StereoImagerComponent : public juce::Component, public juce::Slider::Listener
{
public:
    StereoImagerComponent()
    {
        // Inicialización básica
    }

    ~StereoImagerComponent() override
    {
        // Eliminar listeners al destruir
        if (lowWidthSlider) lowWidthSlider->removeListener(this);
        if (midWidthSlider) midWidthSlider->removeListener(this);
        if (highWidthSlider) highWidthSlider->removeListener(this);
    }

    void setSliders(juce::Slider* low, juce::Slider* mid, juce::Slider* high)
    {
        lowWidthSlider = low;
        midWidthSlider = mid;
        highWidthSlider = high;

        if (low) low->addListener(this);
        if (mid) mid->addListener(this);
        if (high) high->addListener(this);

        repaint();
    }

    void sliderValueChanged(juce::Slider* slider) override
    {
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xFF0a0a0a));

        int numCards = 3;
        int cardSpacing = 20;
        int totalWidth = getWidth();
        int cardWidth = (totalWidth - (cardSpacing * (numCards + 1))) / numCards;
        int cardHeight = 180;
        int startY = 30;

        juce::String titles[] = { 
            "BAND 1: SUB/BASS (<250 HZ)", 
            "BAND 2: MID BODY (250HZ - 4KHZ)", 
            "BAND 3: HIGH AIR (>4 KHZ)" 
        };

        juce::Slider* sliders[] = { lowWidthSlider, midWidthSlider, highWidthSlider };

        for (int i = 0; i < numCards; ++i)
        {
            int x = cardSpacing + i * (cardWidth + cardSpacing);
            int y = startY;

            // Dibujar el fondo de la tarjeta
            g.setColour(juce::Colour(0xFF151515));
            g.fillRoundedRectangle(juce::Rectangle<float>(x, y, cardWidth, cardHeight), 8.0f);

            // Dibujar el borde de la tarjeta (morado sutil)
            g.setColour(juce::Colour(0xFF3a2a4a));
            g.drawRoundedRectangle(juce::Rectangle<float>(x, y, cardWidth, cardHeight), 8.0f, 1.0f);

            // Dibujar el título
            g.setColour(juce::Colour(0xFF888888));
            g.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
            g.drawText(titles[i], 
                       juce::Rectangle<float>(x, y - 20, cardWidth, 20), 
                       juce::Justification::centred);

            // Dibujar el rectángulo visual del campo estéreo
            if (sliders[i])
            {
                float value = sliders[i]->getValue(); // 0 a 200
                float normalizedWidth = value / 200.0f; // 0.0 a 1.0

                // Área del rectángulo visual dentro de la tarjeta
                int rectX = x + 30;
                int rectY = y + 30;
                int rectWidth = cardWidth - 60;
                int rectHeight = cardHeight - 80;

                // Ancho del rectángulo morado (proporcional al valor)
                int fillWidth = (int)(rectWidth * normalizedWidth);
                if (fillWidth < 2) fillWidth = 2; // Mínimo 2px para que se vea

                // Centrar el rectángulo
                int fillX = rectX + (rectWidth - fillWidth) / 2;

                // Dibujar el rectángulo morado
                g.setColour(juce::Colour(0xFF9D4EDD));
                g.fillRect(juce::Rectangle<float>(fillX, rectY, fillWidth, rectHeight));

                // Dibujar el borde del rectángulo
                g.setColour(juce::Colour(0xFFB070E0));
                g.drawRect(juce::Rectangle<float>(fillX, rectY, fillWidth, rectHeight), 1.0f);

                // Dibujar la línea central (referencia)
                g.setColour(juce::Colour(0xFF444444));
                g.drawLine(rectX + rectWidth / 2, rectY, rectX + rectWidth / 2, rectY + rectHeight, 1.0f);

                // Dibujar el texto del porcentaje debajo del rectángulo
                g.setColour(juce::Colour(0xFF9D4EDD));
                g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
                juce::String percentText = juce::String(value, 1) + " %";
                g.drawText(percentText,
                           juce::Rectangle<float>(x, rectY + rectHeight + 5, cardWidth, 20),
                           juce::Justification::centred);
            }
        }
    }

    void resized() override
    {
        // Aquí posicionaremos los sliders y visualizadores en los siguientes pasos
    }

private:
    juce::Slider* lowWidthSlider = nullptr;
    juce::Slider* midWidthSlider = nullptr;
    juce::Slider* highWidthSlider = nullptr;
};