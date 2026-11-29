#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    setSize (800, 500);
    setResizable (true, true);
}

SynthRitualMasteringEditor::~SynthRitualMasteringEditor()
{
}

void SynthRitualMasteringEditor::paint (juce::Graphics& g)
{
    // Fondo oscuro
    g.fillAll (SynthRitualColors::backgroundDark);
    
    // Título
    g.setColour (SynthRitualColors::textMain);
    g.setFont (20.0f);
    g.drawText ("SYNTH RITUAL • MASTERING SUITE", getLocalBounds().removeFromTop(40), juce::Justification::centred);
    
    // Subtítulo
    g.setColour (SynthRitualColors::textDim);
    g.setFont (12.0f);
    g.drawText ("ANALOG / DIGITAL HYBRID", getLocalBounds().removeFromTop(20), juce::Justification::centred);
    
    // Footer
    g.setColour (SynthRitualColors::textDim);
    g.setFont (10.0f);
    g.drawText ("DSP Engine 64-bit / Ready", getLocalBounds().removeFromBottom(30), juce::Justification::centredLeft);
    g.drawText ("SYNTH RITUAL • VST3 / AU Mastering Chain", getLocalBounds().removeFromBottom(30), juce::Justification::centredRight);
}

void SynthRitualMasteringEditor::resized()
{
    // Aquí configuraremos las pestañas y perillas en el siguiente paso
}
