#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>

class SynthRitualMasteringEditor : public juce::AudioProcessorEditor
{
public:
    SynthRitualMasteringEditor (SynthRitualMasteringProcessor&);
    ~SynthRitualMasteringEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    SynthRitualMasteringProcessor& processorRef;

    // Nuestro diseño personalizado
    CustomLookAndFeel customLookAndFeel;

    // Componentes básicos de la interfaz
    juce::Label headerLabel;
    juce::Label subHeaderLabel;
    juce::TextButton activeButton;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};
