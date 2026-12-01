#include "CustomLookAndFeel.h"

CustomLookAndFeel::CustomLookAndFeel()
{
    bgDark = juce::Colour(0xFF121212);
    bgPanel = juce::Colour(0xFF1E1E1E);
    textMain = juce::Colour(0xFFFFFFFF);
    textDim = juce::Colour(0xFF888888);

    // Configuración de fuentes globales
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

    // 1. Dibujar el arco de fondo (gris oscuro)
    juce::Path backgroundArc;
    backgroundArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, rotaryEndAngle, true);
    g.setColour(juce::Colour(0xFF333333));
    g.strokePath(backgroundArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 2. Dibujar el arco de valor (usando el color asignado al slider)
    juce::Path valueArc;
    valueArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f, rotaryStartAngle, toAngle, true);
    g.setColour(slider.findColour(juce::Slider::rotarySliderFillColourId));
    g.strokePath(valueArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    // 3. Dibujar el punto central (el "núcleo" de la perilla)
    auto dotRadius = radiusToUse * 0.15f;
    g.setColour(slider.findColour(juce::Slider::thumbColourId));
    g.fillEllipse(centre.x - dotRadius, centre.y - dotRadius, dotRadius * 2.0f, dotRadius * 2.0f);
}

void CustomLookAndFeel::drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height,
                                         float sliderPos, float minSliderPos, float maxSliderPos,
                                         const juce::Slider::SliderStyle style, juce::Slider& slider)
{
    auto trackWidth = juce::jmin(6.0f, slider.isHorizontal() ? (float)height : (float)width);
    juce::Point<float> startPoint(slider.isHorizontal() ? (float)x : (float)x + width * 0.5f,
                                  slider.isHorizontal() ? (float)y + height * 0.5f : (float)(y + height));
    juce::Point<float> endPoint(slider.isHorizontal() ? (float)(x + width) : startPoint.x,
                                slider.isHorizontal() ? startPoint.y : (float)y);

    juce::Path backgroundTrack;
    backgroundTrack.startNewSubPath(startPoint);
    backgroundTrack.lineTo(endPoint);
    g.setColour(juce::Colour(0xFF333333));
    g.strokePath(backgroundTrack, juce::PathStrokeType(trackWidth, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

    juce::Path valueTrack;
    juce::Point<float> minPoint, maxPoint, thumbPoint;
    minPoint = startPoint;
    maxPoint = endPoint;
    thumbPoint = sliderPos <= minSliderPos ? minPoint : sliderPos >= maxSliderPos ? maxPoint : juce::Point<float>(juce::jmap(sliderPos, minSliderPos, maxSliderPos, startPoint.x, endPoint.x), juce::jmap(sliderPos, minSliderPos, maxSliderPos, startPoint.y, endPoint.y));

    valueTrack.startNewSubPath(minPoint);
    valueTrack.lineTo(thumbPoint);
    g.setColour(slider.findColour(juce::Slider::thumbColourId));
    g.strokePath(valueTrack, juce::PathStrokeType(trackWidth, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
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
