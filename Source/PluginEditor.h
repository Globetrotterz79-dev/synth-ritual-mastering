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

    CustomLookAndFeel customLookAndFeel;

    // Componente principal de pestañas
    juce::TabbedComponent tabbedComp;
    
    // Paneles vacíos para cada pestaña (los llenaremos después)
    juce::Component eqPanel;
    juce::Component imagerPanel;
    juce::Component tapePanel;
    juce::Component compPanel;
    juce::Component limiterPanel;

    juce::Label headerLabel;
    juce::TextButton activeButton;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};
