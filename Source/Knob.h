#pragma once
#include <juce_gui_basics/juce_gui_basics.h>
#include <juce_audio_processors/juce_audio_processors.h>

class Knob : public juce::Component, public juce::Slider::Listener
{
public:
    Knob(juce::AudioProcessorValueTreeState& apvts, juce::String parameterID, juce::String labelText);
    ~Knob() override;

    void resized() override;
    void sliderValueChanged(juce::Slider* slider) override;

    // Método público para cambiar el color del arco
    void setColour(juce::Colour newColour);

private:
    juce::Slider slider;
    juce::Label nameLabel;
    juce::Label valueLabel;
    
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
};
