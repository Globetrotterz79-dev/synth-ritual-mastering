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

// --- ARREGLO DEL BOTÓN ACTIVE ---
void CustomLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                         bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    (void)shouldDrawButtonAsHighlighted;
    (void)shouldDrawButtonAsDown;
    
    auto bounds = button.getLocalBounds().toFloat().reduced(2.0f);
    auto cornerSize = bounds.getHeight() / 2.0f; // Forma de píldora
    
    if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0)
        return;
    
    if (button.getToggleState())
    {
        // ESTADO ACTIVO: Fondo verde brillante, texto negro
        g.setColour(juce::Colour(0xFF00FF88));
        g.fillRoundedRectangle(bounds, cornerSize);
        g.setColour(juce::Colour(0xFF000000));
    }
    else
    {
        // ESTADO INACTIVO: Fondo oscuro, borde gris, texto gris
        g.setColour(juce::Colour(0xFF222222));
        g.fillRoundedRectangle(bounds, cornerSize);
        g.setColour(juce::Colour(0xFF888888));
        g.drawRoundedRectangle(bounds, cornerSize, 1.0f);
    }
    
    g.setFont(juce::Font(juce::FontOptions(11.0f, juce::Font::bold)));
    g.drawText(button.getButtonText(), bounds.toNearestInt(), juce::Justification::centred);
}

void CustomLookAndFeel::drawTabButton (juce::TabBarButton& button, juce::Graphics& g,
                                       bool isMouseOver, bool isMouseDown)
{
    (void)isMouseOver;
    (void)isMouseDown;
    
    auto area = button.getBounds();
    
    if (area.getWidth() <= 0 || area.getHeight() <= 0)
        return;
    
    auto isSelected = button.getToggleState();
    
    g.setColour(isSelected ? juce::Colour(0xFF1a1a1a) : juce::Colour(0xFF0a0a0a));
    g.fillRect(area);

    g.setColour(isSelected ? juce::Colours::white : juce::Colour(0xFF888888));
    g.setFont(juce::Font(juce::FontOptions(13.0f, juce::Font::bold)));
    g.drawText(button.getButtonText(), area, juce::Justification::centred);
    
    if (isSelected)
    {
        g.setColour(juce::Colour(0xFF00D4FF));
        auto bottomArea = area.removeFromBottom(2);
        g.fillRect(bottomArea);
    }
}