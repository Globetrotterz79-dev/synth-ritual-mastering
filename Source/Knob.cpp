#include "Knob.h"

Knob::Knob(juce::AudioProcessorValueTreeState& apvts, juce::String parameterID, juce::String labelText)
{
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF00D4FF));
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFFFFFFF));
    
    // FIX: Crear el attachment ANTES de añadir el slider a la vista
    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, parameterID, slider);
    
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

    // FIX: Añadir el listener después de todo lo demás
    slider.addListener(this);
}

Knob::~Knob()
{
    slider.removeListener(this);
}

void Knob::resized()
{
    auto area = getLocalBounds();
    if (area.isEmpty()) return;

    // Slider ocupa la parte superior, dejando espacio para los labels abajo
    auto sliderArea = area.removeFromTop(area.getHeight() - 30);
    slider.setBounds(sliderArea);

    auto nameArea = area.removeFromTop(15);
    nameLabel.setBounds(nameArea);

    valueLabel.setBounds(area);
}

void Knob::sliderValueChanged(juce::Slider* s)
{
    // FIX: Verificar que el slider que notifica es el nuestro
    if (s == &slider)
    {
        valueLabel.setText(s->getTextFromValue(s->getValue()), juce::NotificationType::dontSendNotification);
    }
}

void Knob::setArcColour(juce::Colour newColour)
{
    slider.setColour(juce::Slider::rotarySliderFillColourId, newColour);
}