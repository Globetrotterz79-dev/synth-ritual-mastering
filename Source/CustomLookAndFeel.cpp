#include "CustomLookAndFeel.h"

CustomLookAndFeel::CustomLookAndFeel()
{
    bgDark = juce::Colour(0xFF121212);
    bgPanel = juce::Colour(0xFF1E1E1E);
    textMain = juce::Colour(0xFFFFFFFF);
    textDim = juce::Colour(0xFF888888);
    // FIX: Eliminado setDefaultSansSerifTypefaceName para evitar crash si la fuente no carga
}

void CustomLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, const float rotaryStartAngle,
                                         const float rotaryEndAngle, juce::Slider& slider)
{
    // FIX: Verificación de bounds válidos
    if (width <= 0 || height <= 0)
        return;

    auto radius = juce::jmin(width, height) / 2.0f;
    auto centre = juce::Point<float>(static_cast<float>(x) + static_cast<float>(width) * 0.5f,
                                     static_cast<float>(y) + static_cast<float>(height) * 0.5f);
    auto radiusToUse = radius - 4.0f;
    auto toAngle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
    auto lineW = 3.0f;
    auto arcRadius = radiusToUse - lineW * 0.5f;

    juce::Path backgroundArc;
    backgroundArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xFF333333));
    g.strokePath(backgroundArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path valueArc;
    valueArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, toAngle, true);
    g.setColour(slider.findColour(juce::Slider::rotarySliderFillColourId));
    g.strokePath(valueArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    auto dotRadius = radiusToUse * 0.15f;
    g.setColour(slider.findColour(juce::Slider::thumbColourId));
    g.fillEllipse(centre.x - dotRadius, centre.y - dotRadius, dotRadius * 2.0f, dotRadius * 2.0f);
}

void CustomLookAndFeel::drawToggleButton(juce::Graphics& g, juce::ToggleButton& button,
                                         bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown)
{
    (void)shouldDrawButtonAsHighlighted;
    (void)shouldDrawButtonAsDown;
    
    auto bounds = button.getLocalBounds().toFloat().reduced(4.0f);
    
    // FIX: Verificación de bounds válidos
    if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0)
        return;
    
    auto cornerSize = 4.0f;
    g.setColour(button.getToggleState() ? juce::Colour(0xFF00D4FF) : juce::Colour(0xFF333333));
    g.fillRoundedRectangle(bounds, cornerSize);
    g.setColour(juce::Colours::white);
    g.setFont(juce::Font(juce::FontOptions(12.0f)));
    g.drawText(button.getButtonText(), bounds.toNearestInt(), juce::Justification::centred);
}

void CustomLookAndFeel::drawTabButton (juce::TabBarButton& button, juce::Graphics& g,
                                       bool isMouseOver, bool isMouseDown)
{
    (void)isMouseOver;
    (void)isMouseDown;
    
    auto area = button.getBounds();
    
    // FIX: Verificación de bounds válidos
    if (area.getWidth() <= 0 || area.getHeight() <= 0)
        return;
    
    auto isSelected = button.getToggleState();
    
    // Color de fondo de la pestaña
    if (isSelected)
    {
        g.setColour(juce::Colour(0xFF2A2A2A));
    }
    else
    {
        g.setColour(juce::Colour(0xFF1E1E1E));
    }
    g.fillRect(area);

    // Texto de la pestaña
    g.setColour(isSelected ? juce::Colours::white : juce::Colour(0xFF888888));
    g.setFont(juce::Font(juce::FontOptions(14.0f)));
    g.drawText(button.getButtonText(), area, juce::Justification::centred);
    
    // Línea de color debajo de la pestaña activa
    if (isSelected)
    {
        g.setColour(juce::Colour(0xFF00D4FF));
        auto bottomArea = area.removeFromBottom(2);
        g.fillRect(bottomArea);
    }
}