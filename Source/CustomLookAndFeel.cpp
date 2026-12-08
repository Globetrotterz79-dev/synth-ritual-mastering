#include "CustomLookAndFeel.h"

CustomLookAndFeel::CustomLookAndFeel()
{
    bgDark = juce::Colour(0xFF0a0a0a);
    bgPanel = juce::Colour(0xFF1a1a1a);
    textMain = juce::Colour(0xFFFFFFFF);
    textDim = juce::Colour(0xFF888888);
}

void CustomLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, const float rotaryStartAngle,
                                         const float rotaryEndAngle, juce::Slider& slider)
{
    if (width <= 0 || height <= 0)
        return;

    auto radius = juce::jmin(width, height) / 2.0f;
    auto centre = juce::Point<float>(static_cast<float>(x) + static_cast<float>(width) * 0.5f,
                                     static_cast<float>(y) + static_cast<float>(height) * 0.5f);
    auto radiusToUse = radius - 4.0f;
    
    if (radiusToUse <= 0.0f)
        return;
    
    auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    auto lineW = 3.5f;
    auto arcRadius = radiusToUse - lineW * 0.5f;

    // Arco de fondo
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xFF444444));
    g.strokePath(backgroundArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Arco de valor
    juce::Path valueArc;
    valueArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, toAngle, true);
    g.setColour(slider.findColour(juce::Slider::rotarySliderFillColourId));
    g.strokePath(valueArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Indicador de posición
    auto indicatorLength = radiusToUse * 0.7f;
    auto indicatorX = centre.x + std::cos(toAngle) * indicatorLength;
    auto indicatorY = centre.y + std::sin(toAngle) * indicatorLength;
    
    juce::Path indicatorLine;
    indicatorLine.startNewSubPath(centre.x, centre.y);
    indicatorLine.lineTo(indicatorX, indicatorY);
    g.setColour(slider.findColour(juce::Slider::thumbColourId));
    g.strokePath(indicatorLine, juce::PathStrokeType(2.0f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // Círculo central
    auto dotRadius = radiusToUse * 0.20f;
    g.setColour(juce::Colour(0xFF1a1a1a));
    g.fillEllipse(centre.x - dotRadius, centre.y - dotRadius, dotRadius * 2.0f, dotRadius * 2.0f);
    g.setColour(juce::Colour(0xFF555555));
    g.drawEllipse(centre.x - dotRadius, centre.y - dotRadius, dotRadius * 2.0f, dotRadius * 2.0f, 1.5f);
}

void CustomLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                         bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    (void)shouldDrawButtonAsHighlighted;
    (void)shouldDrawButtonAsDown;
    
    auto bounds = button.getLocalBounds().toFloat().reduced(2.0f);
    auto cornerSize = bounds.getHeight() / 2.0f;
    
    if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0)
        return;
    
    if (button.getToggleState())
    {
        g.setColour(juce::Colour(0xFF00FF88));
        g.fillRoundedRectangle(bounds, cornerSize);
        g.setColour(juce::Colour(0xFF000000));
    }
    else
    {
        g.setColour(juce::Colour(0xFF222222));
        g.fillRoundedRectangle(bounds, cornerSize);
        g.setColour(juce::Colour(0xFF888888));
        g.drawRoundedRectangle(bounds, cornerSize, 1.0f);
    }
    
    g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    g.drawText(button.getButtonText(), bounds.toNearestInt(), juce::Justification::centred);
}

// Función auxiliar para dibujar iconos simples
static void drawIcon(juce::Graphics& g, const juce::String& iconName, float x, float y, float size)
{
    g.setColour(juce::Colour(0xFF888888));
    
    if (iconName == "EQ")
    {
        // Icono de sliders verticales (≡)
        float barWidth = size * 0.15f;
        float spacing = size * 0.3f;
        for (int i = 0; i < 3; ++i)
        {
            float barX = x + i * spacing;
            float barHeight = size * (0.5f + (i % 2) * 0.3f);
            float barY = y + (size - barHeight) * 0.5f;
            g.fillRect(barX, barY, barWidth, barHeight);
        }
    }
    else if (iconName == "Imager")
    {
        // Icono de onda (〰)
        juce::Path wave;
        wave.startNewSubPath(x, y + size * 0.5f);
        wave.quadraticTo(x + size * 0.25f, y, x + size * 0.5f, y + size * 0.5f);
        wave.quadraticTo(x + size * 0.75f, y + size, x + size, y + size * 0.5f);
        g.strokePath(wave, juce::PathStrokeType(2.0f));
    }
    else if (iconName == "Tape")
    {
        // Icono de cinta/reel (◉)
        g.drawEllipse(x, y, size, size, 2.0f);
        g.fillEllipse(x + size * 0.35f, y + size * 0.35f, size * 0.3f, size * 0.3f);
    }
    else if (iconName == "Comp")
    {
        // Icono de flechas de compresión (⤢)
        juce::Path arrows;
        arrows.startNewSubPath(x, y + size * 0.2f);
        arrows.lineTo(x + size * 0.3f, y + size * 0.5f);
        arrows.lineTo(x, y + size * 0.8f);
        arrows.startNewSubPath(x + size, y + size * 0.2f);
        arrows.lineTo(x + size * 0.7f, y + size * 0.5f);
        arrows.lineTo(x + size, y + size * 0.8f);
        g.strokePath(arrows, juce::PathStrokeType(2.0f));
    }
    else if (iconName == "Limiter")
    {
        // Icono de flechas hacia afuera (⤡)
        juce::Path arrows;
        arrows.startNewSubPath(x + size * 0.2f, y);
        arrows.lineTo(x + size * 0.5f, y + size * 0.3f);
        arrows.lineTo(x + size * 0.8f, y);
        arrows.startNewSubPath(x + size * 0.2f, y + size);
        arrows.lineTo(x + size * 0.5f, y + size * 0.7f);
        arrows.lineTo(x + size * 0.8f, y + size);
        g.strokePath(arrows, juce::PathStrokeType(2.0f));
    }
}

void CustomLookAndFeel::drawTabButton(juce::TabBarButton& button, juce::Graphics& g,
                                      bool isMouseOver, bool isMouseDown)
{
    (void)isMouseOver;
    (void)isMouseDown;
    
    auto area = button.getBounds();
    
    if (area.getWidth() <= 0 || area.getHeight() <= 0)
        return;
    
    auto isSelected = button.getToggleState();
    auto buttonText = button.getButtonText();
    
    // Fondo de la pestaña
    g.setColour(isSelected ? juce::Colour(0xFF1a1a1a) : juce::Colour(0xFF0a0a0a));
    g.fillRect(area);

    // Determinar el color y icono según la pestaña
    juce::Colour tabColor;
    juce::String iconName;
    
    if (buttonText.contains("EQ"))
    {
        tabColor = juce::Colour(0xFF00D4FF);
        iconName = "EQ";
    }
    else if (buttonText.contains("Imager"))
    {
        tabColor = juce::Colour(0xFF9D4EDD);
        iconName = "Imager";
    }
    else if (buttonText.contains("Tape"))
    {
        tabColor = juce::Colour(0xFFFF9F1C);
        iconName = "Tape";
    }
    else if (buttonText.contains("Compressor"))
    {
        tabColor = juce::Colour(0xFF2EC4B6);
        iconName = "Comp";
    }
    else if (buttonText.contains("Maximizer") || buttonText.contains("Limiter"))
    {
        tabColor = juce::Colour(0xFFFF006E);
        iconName = "Limiter";
    }
    else
    {
        tabColor = juce::Colour(0xFF888888);
        iconName = "EQ";
    }

    // CORREGIDO: Reducir tamaño de fuente para que quepa todo
    float iconSize = 14.0f;
    float spacing = 6.0f;
    
    // Fuente más pequeña (11px en lugar de 13px)
    g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    float textWidth = g.getCurrentFont().getStringWidth(buttonText);
    
    // Ancho total del contenido (icono + espacio + texto)
    float contentWidth = iconSize + spacing + textWidth;
    
    // Posición X para centrar el contenido
    float startX = (area.getWidth() - contentWidth) * 0.5f;
    float centerY = (area.getHeight() - iconSize) * 0.5f;
    
    // Dibujar icono
    drawIcon(g, iconName, startX, centerY, iconSize);
    
    // Dibujar texto (a la derecha del icono)
    g.setColour(isSelected ? juce::Colours::white : juce::Colour(0xFF888888));
    float textX = startX + iconSize + spacing;
    g.drawText(buttonText, 
               juce::Rectangle<float>(textX, area.getY(), textWidth, area.getHeight()),
               juce::Justification::centredLeft);
    
    // Línea de color debajo de la pestaña activa
    if (isSelected)
    {
        g.setColour(tabColor);
        auto bottomArea = area.removeFromBottom(3);
        g.fillRect(bottomArea);
    }
}