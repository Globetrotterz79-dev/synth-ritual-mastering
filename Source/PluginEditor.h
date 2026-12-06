#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include "Knob.h"
#include <juce_gui_basics/juce_gui_basics.h>

class LevelMeter : public juce::Component, public juce::Timer
{
public:
    LevelMeter(SynthRitualMasteringProcessor& p) : proc(p) 
    { 
        startTimerHz(30);
    }
    
    ~LevelMeter() override
    {
        stopTimer();
    }
    
    void timerCallback() override 
    { 
        repaint(); 
    }
    
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float levelL = proc.outputLevelLeft.load();
        float levelR = proc.outputLevelRight.load();
        
        float widthL = juce::jlimit(0.0f, 1.0f, juce::jmap(levelL, -60.0f, 0.0f, 0.0f, 1.0f));
        float widthR = juce::jlimit(0.0f, 1.0f, juce::jmap(levelR, -60.0f, 0.0f, 0.0f, 1.0f));
        
        g.setColour(juce::Colour(0xFF111111));
        g.fillRect(bounds);
        
        g.setColour(juce::Colour(0xFF00D4FF));
        g.fillRect(0.0f, 0.0f, bounds.getWidth() * widthL, bounds.getHeight() / 2.0f);
        
        g.setColour(juce::Colour(0xFFFF006E));
        g.fillRect(0.0f, bounds.getHeight() / 2.0f, bounds.getWidth() * widthR, bounds.getHeight() / 2.0f);
    }

private:
    SynthRitualMasteringProcessor& proc;
};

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

    // FIX CRÍTICO: tabbedComp debe declararse ANTES que los paneles.
    // C++ destruye en orden inverso. Si se destruye después, accede a memoria borrada y crashea.
    juce::TabbedComponent tabbedComp;
    juce::Component eqPanel, imagerPanel, tapePanel, compPanel, limiterPanel;
    
    juce::Label headerLabel;
    juce::TextButton activeButton;
    LevelMeter levelMeter;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> activeAttachment;

    std::unique_ptr<Knob> lowGainKnob, lowFreqKnob;
    std::unique_ptr<Knob> midGainKnob, midFreqKnob;
    std::unique_ptr<Knob> highGainKnob, highFreqKnob;

    std::unique_ptr<Knob> lowWidthKnob, midWidthKnob, highWidthKnob;
    std::unique_ptr<Knob> tapeDriveKnob, warmthKnob, dryWetKnob;
    std::unique_ptr<Knob> thresholdKnob, ratioKnob, attackKnob, releaseKnob, makeupKnob;
    std::unique_ptr<Knob> inputGainKnob, truePeakKnob;

    // ===== NUEVO: Sliders nativos de JUCE para prueba de aislamiento =====
    juce::Slider lowGainSlider, lowFreqSlider, midGainSlider, midFreqSlider, highGainSlider, highFreqSlider;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> lowGainAttachment, lowFreqAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> midGainAttachment, midFreqAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment> highGainAttachment, highFreqAttachment;
    // =====================================================================

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};