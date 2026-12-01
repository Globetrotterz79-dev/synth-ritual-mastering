#include "CustomLookAndFeel.h"

CustomLookAndFeel::CustomLookAndFeel()
{
    bgDark = juce::Colour(0xFF121212);
    bgPanel = juce::Colour(0xFF1E1E1E);
    textMain = juce::Colour(0xFFFFFFFF);
    textDim = juce::Colour(0xFF888888);
    setDefaultSansSerifTypefaceName("Arial");
}

void CustomLookAndFeel::drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, const float rotaryStartAngle,
                                         const float rotaryEndAngle, juce::Slider& slider)
{
    auto radius = juce::jmin(width, height) / 2.0f;
    auto centre = juce::Point<float>(x + width * 0.5f, y + height * 0.5f);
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
    auto bounds = button.getLocalBounds().toFloat().reduced(4.0f);
    auto cornerSize = 4.0f;
    g.setColour(button.getToggleState() ? juce::Colour(0xFF00D4FF) : juce::Colour(0xFF333333));
    g.fillRoundedRectangle(bounds, cornerSize);
    g.setColour(juce::Colours::white);
    g.setFont(12.0f);
    g.drawText(button.getButtonText(), bounds.toNearestInt(), juce::Justification::centred);
}

void CustomLookAndFeel::drawTabButton (juce::TabBarButton& button, juce::Graphics& g,
                                       bool isMouseOver, bool isMouseDown)
{
    auto area = button.getBounds();
    auto isSelected = button.getToggleState();
    
    if (isSelected)
    {
        g.setColour(button.findColour(juce::TabbedButtonBar::frontTabColourId));
    }
    else
    {
        g.setColour(juce::Colour(0xFF1E1E1E));
    }
    g.fillRect(area);

    g.setColour(isSelected ? juce::Colours::white : juce::Colour(0xFF888888));
    g.setFont(14.0f);
    g.drawText(button.getButtonText(), area, juce::Justification::centred);
    
    if (isSelected)
    {
        g.setColour(button.findColour(juce::TabbedButtonBar::frontTabColourId));
        g.fillRect(area.removeFromBottom(2));
    }
}

void CustomLookAndFeel::drawTabAreaBehindFrontTab (juce::TabbedButtonBar& bar, juce::Graphics& g,
                                                   int w, int h)
{
    g.setColour(juce::Colour(0xFF121212));
    g.fillRect(0, 0, w, h);
}
