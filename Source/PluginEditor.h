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

    // NUEVO: Conexión del botón al parámetro "active"
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> activeAttachment;

    std::unique_ptr<Knob> lowGainKnob, lowFreqKnob;
    std::unique_ptr<Knob> midGainKnob, midFreqKnob;
    std::unique_ptr<Knob> highGainKnob, highFreqKnob;

    std::unique_ptr<Knob> lowWidthKnob, midWidthKnob, highWidthKnob;
    std::unique_ptr<Knob> tapeDriveKnob, warmthKnob, dryWetKnob;
    std::unique_ptr<Knob> thresholdKnob, ratioKnob, attackKnob, releaseKnob, makeupKnob;
    std::unique_ptr<Knob> inputGainKnob, truePeakKnob;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};
