#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p),
      tabbedComp(juce::TabbedButtonBar::TabsAtTop),
      levelMeter(p)
{
    setLookAndFeel(&customLookAndFeel);
    setSize (800, 500);
    setResizable (true, true);

    headerLabel.setText("SYNTH RITUAL - MASTERING SUITE", juce::NotificationType::dontSendNotification);
    headerLabel.setJustificationType(juce::Justification::centred);
    headerLabel.setFont(juce::Font(juce::FontOptions(20.0f, juce::Font::bold)));
    headerLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
    addAndMakeVisible(headerLabel);

    activeButton.setButtonText("ACTIVE");
    addAndMakeVisible(activeButton);

    activeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "active", activeButton);

    // PESTAÑAS
    tabbedComp.addTab("EQ Multiband", juce::Colour(0xFF00D4FF), &eqPanel, false);
    tabbedComp.addTab("Stereo Imager", juce::Colour(0xFF9D4EDD), &imagerPanel, false);
    tabbedComp.addTab("Tape Saturation", juce::Colour(0xFFFF9F1C), &tapePanel, false);
    tabbedComp.addTab("Bus Compressor", juce::Colour(0xFF2EC4B6), &compPanel, false);
    tabbedComp.addTab("Maximizer / Limiter", juce::Colour(0xFFFF006E), &limiterPanel, false);
    addAndMakeVisible(tabbedComp);

    // KNOBS DE EQ (6 knobs en 2 filas de 3)
    lowGainKnob = std::make_unique<Knob>(processorRef.parameters, "lowGain", "LOW GAIN");
    lowGainKnob->setColour(juce::Colour(0xFF00D4FF));
    addAndMakeVisible(*lowGainKnob);

    lowFreqKnob = std::make_unique<Knob>(processorRef.parameters, "lowFreq", "LOW FREQ");
    lowFreqKnob->setColour(juce::Colour(0xFF00D4FF));
    addAndMakeVisible(*lowFreqKnob);

    midGainKnob = std::make_unique<Knob>(processorRef.parameters, "midGain", "MID GAIN");
    midGainKnob->setColour(juce::Colour(0xFF00D4FF));
    addAndMakeVisible(*midGainKnob);

    midFreqKnob = std::make_unique<Knob>(processorRef.parameters, "midFreq", "MID FREQ");
    midFreqKnob->setColour(juce::Colour(0xFF00D4FF));
    addAndMakeVisible(*midFreqKnob);

    highGainKnob = std::make_unique<Knob>(processorRef.parameters, "highGain", "HIGH GAIN");
    highGainKnob->setColour(juce::Colour(0xFF00D4FF));
    addAndMakeVisible(*highGainKnob);

    highFreqKnob = std::make_unique<Knob>(processorRef.parameters, "highFreq", "HIGH FREQ");
    highFreqKnob->setColour(juce::Colour(0xFF00D4FF));
    addAndMakeVisible(*highFreqKnob);

    addAndMakeVisible(levelMeter);
}

SynthRitualMasteringEditor::~SynthRitualMasteringEditor()
{
    setLookAndFeel(nullptr);
}

void SynthRitualMasteringEditor::paint (juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF121212));
    
    auto footerArea = getLocalBounds().removeFromBottom(30);
    g.setColour(juce::Colour(0xFF1E1E1E));
    g.fillRect(footerArea);
    g.setColour(juce::Colour(0xFF888888));
    g.setFont(juce::Font(juce::FontOptions(10.0f)));
    g.drawText("SYNTH RITUAL VST3 / AU Mastering Chain", footerArea.removeFromLeft(200), juce::Justification::centredLeft);
    g.drawText("DSP Engine 64-bit / Ready", footerArea, juce::Justification::centredRight);
}

void SynthRitualMasteringEditor::resized()
{
    auto bounds = getLocalBounds();
    auto headerArea = bounds.removeFromTop(60);
    headerLabel.setBounds(headerArea.removeFromTop(35));
    activeButton.setBounds(headerArea.removeFromRight(100).reduced(10));
    tabbedComp.setBounds(bounds);

    // POSICIONAR LOS 6 KNOBS DE EQ (2 filas x 3 columnas)
    int knobSize = 100;
    int spacing = 30;
    int startX = 50;
    int startY = 80;

    lowGainKnob->setBounds(startX, startY, knobSize, knobSize + 40);
    lowFreqKnob->setBounds(startX + knobSize + spacing, startY, knobSize, knobSize + 40);
    midGainKnob->setBounds(startX + (knobSize + spacing) * 2, startY, knobSize, knobSize + 40);
    midFreqKnob->setBounds(startX, startY + knobSize + 50, knobSize, knobSize + 40);
    highGainKnob->setBounds(startX + knobSize + spacing, startY + knobSize + 50, knobSize, knobSize + 40);
    highFreqKnob->setBounds(startX + (knobSize + spacing) * 2, startY + knobSize + 50, knobSize, knobSize + 40);

    // LEVEL METER EN EL FOOTER
    auto footerArea = getLocalBounds().removeFromBottom(30);
    if (footerArea.getWidth() > 310 && footerArea.getHeight() > 10)
    {
        levelMeter.setBounds(footerArea.removeFromRight(300).reduced(5, 5));
    }
    else
    {
        levelMeter.setBounds(0, 0, 0, 0);
    }
}