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

    // RENOMBRADO: antes se llamaba setColour y chocaba con Component::setColour
    void setArcColour(juce::Colour newColour);

private:
    juce::Slider slider;
    juce::Label nameLabel;
    juce::Label valueLabel;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> attachment;
};