#include "Knob.h"

Knob::Knob(juce::AudioProcessorValueTreeState& apvts, juce::String parameterID, juce::String labelText)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF00D4FF));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFFFFFFF));
    addAndMakeVisible(slider);

    nameLabel.setText(labelText, juce::NotificationType::dontSendNotification);
    nameLabel.setJustificationType(juce::Justification::centred);
    nameLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF888888));
    nameLabel.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
    addAndMakeVisible(nameLabel);

    valueLabel.setJustificationType(juce::Justification::centred);
    valueLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFAAAAAA));
    valueLabel.setFont(juce::Font(juce::FontOptions(11.0f)));
    addAndMakeVisible(valueLabel);

    // El attachment configura el rango y el valor del slider automáticamente
    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, parameterID, slider);

    // Escuchamos DESPUÉS de que el attachment haya fijado el valor inicial
    slider.addListener(this);
    sliderValueChanged(&slider);
}

Knob::~Knob()
{
    slider.removeListener(this);
}

void Knob::resized()
{
    auto bounds = getLocalBounds();
    if (bounds.getWidth() < 40 || bounds.getHeight() < 40)
        return;

    slider.setBounds(bounds.removeFromTop(bounds.getHeight() - 30));
    nameLabel.setBounds(bounds.removeFromTop(15));
    valueLabel.setBounds(bounds);
}

void Knob::sliderValueChanged(juce::Slider* s)
{
    valueLabel.setText(s->getTextFromValue(s->getValue()), juce::NotificationType::dontSendNotification);
}

void Knob::setArcColour(juce::Colour newColour)
{
    slider.setColour(juce::Slider::rotarySliderFillColourId, newColour);
}