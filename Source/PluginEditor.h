#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include "Knob.h"
#include <juce_gui_basics/juce_gui_basics.h>

// NUEVO: Componente visual para los medidores de nivel
class LevelMeter : public juce::Component, public juce::Timer
{
public:
    LevelMeter(SynthRitualMasteringProcessor& p) : proc(p) 
    { 
        startTimerHz(30); // Actualizar 30 veces por segundo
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
        
        // Mapear -60dB a 0dB para que ocupe de 0.0 a 1.0 del ancho
        float widthL = juce::jmap(levelL, -60.0f, 0.0f, 0.0f, 1.0f);
        float widthR = juce::jmap(levelR, -60.0f, 0.0f, 0.0f, 1.0f);
        
        // Dibujar fondo oscuro
        g.setColour(juce::Colour(0xFF111111));
        g.fillRect(bounds);
        
        // Dibujar canal Izquierdo (Azul) - Mitad superior
        g.setColour(juce::Colour(0xFF00D4FF));
        g.fillRect(0, 0, bounds.getWidth() * widthL, bounds.getHeight() / 2.0f);
        
        // Dibujar canal Derecho (Rosa) - Mitad inferior
        g.setColour(juce::Colour(0xFFFF006E));
        g.fillRect(0, bounds.getHeight() / 2.0f, bounds.getWidth() * widthR, bounds.getHeight() / 2.0f);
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

    juce::TabbedComponent tabbedComp;
    juce::Component eqPanel, imagerPanel, tapePanel, compPanel, limiterPanel;
    juce::Label headerLabel;
    juce::TextButton activeButton;
    LevelMeter levelMeter; // NUEVO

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
