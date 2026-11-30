#pragma once

#include "PluginProcessor.h"
#include <juce_gui_basics/juce_gui_basics.h>

namespace SynthRitualColors
{
    const juce::Colour backgroundDark = juce::Colour(0xFF121212);
    const juce::Colour panelBackground = juce::Colour(0xFF1E1E1E);
    const juce::Colour textMain = juce::Colour(0xFFFFFFFF);
    const juce::Colour textDim = juce::Colour(0xFF888888);
    
    const juce::Colour eqCyan = juce::Colour(0xFF00D4FF);
    const juce::Colour imagerPurple = juce::Colour(0xFF9D4EDD);
    const juce::Colour tapeOrange = juce::Colour(0xFFFF9F1C);
    const juce::Colour compGreen = juce::Colour(0xFF2EC4B6);
    const juce::Colour limiterPink = juce::Colour(0xFFFF006E);
}

class SynthRitualMasteringEditor : public juce::AudioProcessorEditor
{
public:
    SynthRitualMasteringEditor (SynthRitualMasteringProcessor&);
    ~SynthRitualMasteringEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    SynthRitualMasteringProcessor& processorRef;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};
