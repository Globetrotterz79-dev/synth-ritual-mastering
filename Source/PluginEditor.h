#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include "Knob.h"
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

    juce::TabbedComponent tabbedComp;
    juce::Component eqPanel, imagerPanel, tapePanel, compPanel, limiterPanel;
    juce::Label headerLabel;
    juce::TextButton activeButton;

    // Perillas para Tape Saturation (Naranja)
    std::unique_ptr<Knob> tapeDriveKnob;
    std::unique_ptr<Knob> warmthKnob;
    std::unique_ptr<Knob> dryWetKnob;

    // Perillas para Bus Compressor (Verde)
    std::unique_ptr<Knob> thresholdKnob;
    std::unique_ptr<Knob> ratioKnob;
    std::unique_ptr<Knob> attackKnob;
    std::unique_ptr<Knob> releaseKnob;
    std::unique_ptr<Knob> makeupKnob;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};
