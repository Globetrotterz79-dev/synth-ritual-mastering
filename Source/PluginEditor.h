#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>

// Helper class para actualizar labels cuando cambia el slider
class SliderValueUpdater : public juce::Slider::Listener
{
public:
    SliderValueUpdater(juce::Label& label, const juce::String& suffix)
        : valueLabel(label), valueSuffix(suffix) {}

    void sliderValueChanged(juce::Slider* slider) override
    {
        valueLabel.setText(slider->getTextFromValue(slider->getValue()) + valueSuffix,
                          juce::NotificationType::dontSendNotification);
    }

private:
    juce::Label& valueLabel;
    juce::String valueSuffix;
};

class LevelMeter : public juce::Component, public juce::Timer
{
public:
    LevelMeter(SynthRitualMasteringProcessor& p) : proc(p) 
    { 
        startTimerHz(30);
    }
    
    ~LevelMeter() override { stopTimer(); }
    void timerCallback() override { repaint(); }
    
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

class DarkPanel : public juce::Component
{
public:
    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xFF0a0a0a));
    }
};

// Panel con bordes redondeados para agrupar controles
class RoundedPanel : public juce::Component
{
public:
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        g.setColour(juce::Colour(0xFF1a1a1a));
        g.fillRoundedRectangle(bounds, 12.0f);
    }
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

    juce::TabbedComponent tabbedComp;
    DarkPanel eqPanel, imagerPanel, tapePanel, compPanel, limiterPanel;
    
    // Título de sección EQ
    juce::Label eqSectionTitle;
    RoundedPanel eqKnobsPanel;
    
    juce::Label headerLabel;
    juce::TextButton activeButton;
    LevelMeter levelMeter;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> activeAttachment;

    // EQ
    juce::Slider lowGainSlider, lowFreqSlider, midGainSlider, midFreqSlider, highGainSlider, highFreqSlider;
    juce::Label lowGainLabel, lowFreqLabel, midGainLabel, midFreqLabel, highGainLabel, highFreqLabel;
    juce::Label lowGainValue, lowFreqValue, midGainValue, midFreqValue, highGainValue, highFreqValue;

    // Imager
    juce::Slider lowWidthSlider, midWidthSlider, highWidthSlider;
    juce::Label lowWidthLabel, midWidthLabel, highWidthLabel;
    juce::Label lowWidthValue, midWidthValue, highWidthValue;

    // Tape
    juce::Slider tapeDriveSlider, warmthSlider, dryWetSlider;
    juce::Label tapeDriveLabel, warmthLabel, dryWetLabel;
    juce::Label tapeDriveValue, warmthValue, dryWetValue;

    // Compressor
    juce::Slider thresholdSlider, ratioSlider, attackSlider, releaseSlider, makeupSlider;
    juce::Label thresholdLabel, ratioLabel, attackLabel, releaseLabel, makeupLabel;
    juce::Label thresholdValue, ratioValue, attackValue, releaseValue, makeupValue;

    // Limiter
    juce::Slider inputGainSlider, truePeakSlider;
    juce::Label inputGainLabel, truePeakLabel;
    juce::Label inputGainValue, truePeakValue;
    
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
    std::vector<std::unique_ptr<SliderValueUpdater>> valueUpdaters;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};