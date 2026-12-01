#include "Knob.h"

Knob::Knob(juce::AudioProcessorValueTreeState& apvts, juce::String parameterID, juce::String labelText)
{
    // Configurar el Slider (la parte giratoria)
    slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    slider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF00D4FF)); // Color por defecto (se puede cambiar)
    slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFFFFFFF));
    slider.addListener(this);
    addAndMakeVisible(slider);

    // Configurar la Etiqueta de Nombre (ej: "DRIVE")
    nameLabel.setText(labelText, juce::NotificationType::dontSendNotification);
    nameLabel.setJustificationType(juce::Justification::centred);
    nameLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF888888));
    nameLabel.setFont(juce::Font(juce::FontOptions(10.0f, juce::Font::bold)));
    addAndMakeVisible(nameLabel);

    // Configurar la Etiqueta de Valor (ej: "35.0 %")
    valueLabel.setJustificationType(juce::Justification::centred);
    valueLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFAAAAAA));
    valueLabel.setFont(juce::Font(juce::FontOptions(11.0f)));
    addAndMakeVisible(valueLabel);

    // Conectar al Audio (¡Aquí ocurre la magia funcional!)
    attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(apvts, parameterID, slider);
    
    // Forzar actualización inicial del texto
    sliderValueChanged(&slider);
}

Knob::~Knob()
{
    slider.removeListener(this);
}

void Knob::resized()
{
    // Distribución vertical: Slider arriba, Nombre en medio, Valor abajo
    auto bounds = getLocalBounds();
    slider.setBounds(bounds.removeFromTop(bounds.getHeight() - 30));
    nameLabel.setBounds(bounds.removeFromTop(15));
    valueLabel.setBounds(bounds);
}

void Knob::sliderValueChanged(juce::Slider* slider)
{
    // Actualizar el texto con el valor actual formateado
    valueLabel.setText(slider->getTextFromValue(slider->getValue()), juce::NotificationType::dontSendNotification);
}
