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

    // Perillas EQ (Azul)
    std::unique_ptr<Knob> lowGainKnob, lowFreqKnob;
    std::unique_ptr<Knob> midGainKnob, midFreqKnob;
    std::unique_ptr<Knob> highGainKnob, highFreqKnob;

    // Perillas Imager (Morado)
    std::unique_ptr<Knob> lowWidthKnob, midWidthKnob, highWidthKnob;

    // Perillas Tape (Naranja)
    std::unique_ptr<Knob> tapeDriveKnob, warmthKnob, dryWetKnob;

    // Perillas Comp (Verde)
    std::unique_ptr<Knob> thresholdKnob, ratioKnob, attackKnob, releaseKnob, makeupKnob;

    // Perillas Limiter (Rosa)
    std::unique_ptr<Knob> inputGainKnob, truePeakKnob;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};
