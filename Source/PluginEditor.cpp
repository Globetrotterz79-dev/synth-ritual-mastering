#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p),
      tabbedComp(juce::TabbedButtonBar::TabsAtTop),
      levelMeter(p)
{
    setLookAndFeel(&customLookAndFeel);
    setSize (1000, 600);
    setResizable (true, true);

    // HEADER
    headerLabel.setText("SYNTH RITUAL • MASTERING SUITE", juce::NotificationType::dontSendNotification);
    headerLabel.setJustificationType(juce::Justification::centredLeft);
    headerLabel.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));
    headerLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
    addAndMakeVisible(headerLabel);

    activeButton.setButtonText("ACTIVE");
    activeButton.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF00FF88));
    activeButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF888888));
    activeButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF1a1a1a));
    activeButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF1a1a1a));
    addAndMakeVisible(activeButton);
    activeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "active", activeButton);

    // PESTAÑAS - Fondo negro para todas
    tabbedComp.setColour(juce::TabbedComponent::backgroundColourId, juce::Colour(0xFF0a0a0a));
    tabbedComp.setColour(juce::TabbedComponent::outlineColourId, juce::Colour(0xFF0a0a0a));
    tabbedComp.addTab("EQ Multiband", juce::Colour(0xFF00D4FF), &eqPanel, false);
    tabbedComp.addTab("Stereo Imager", juce::Colour(0xFF9D4EDD), &imagerPanel, false);
    tabbedComp.addTab("Tape Saturation", juce::Colour(0xFFFF9F1C), &tapePanel, false);
    tabbedComp.addTab("Bus Compressor", juce::Colour(0xFF2EC4B6), &compPanel, false);
    tabbedComp.addTab("Maximizer / Limiter", juce::Colour(0xFFFF006E), &limiterPanel, false);
    addAndMakeVisible(tabbedComp);

    // Función auxiliar para crear knobs con label y value box
    auto createKnob = [this](juce::Slider& slider, juce::Label& nameLabel, juce::Label& valueLabel, 
                             const juce::String& paramName, const juce::String& labelText)
    {
        slider.setSliderStyle(juce::Slider::Rotary);
        slider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        addAndMakeVisible(slider);
        
        nameLabel.setText(labelText, juce::NotificationType::dontSendNotification);
        nameLabel.setJustificationType(juce::Justification::centred);
        nameLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF888888));
        nameLabel.setFont(juce::Font(juce::FontOptions(9.0f, juce::Font::bold)));
        addAndMakeVisible(nameLabel);
        
        valueLabel.setJustificationType(juce::Justification::centred);
        valueLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
        valueLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
        addAndMakeVisible(valueLabel);
        
        attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, paramName, slider));
    };

    // EQ
    createKnob(lowGainSlider, lowGainLabel, lowGainValue, "lowGain", "LOW GAIN");
    createKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, "lowFreq", "LOW FREQ");
    createKnob(midGainSlider, midGainLabel, midGainValue, "midGain", "MID GAIN");
    createKnob(midFreqSlider, midFreqLabel, midFreqValue, "midFreq", "MID FREQ");
    createKnob(highGainSlider, highGainLabel, highGainValue, "highGain", "HIGH GAIN");
    createKnob(highFreqSlider, highFreqLabel, highFreqValue, "highFreq", "HIGH FREQ");

    // Imager
    createKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, "lowWidth", "LOW WIDTH");
    createKnob(midWidthSlider, midWidthLabel, midWidthValue, "midWidth", "MID WIDTH");
    createKnob(highWidthSlider, highWidthLabel, highWidthValue, "highWidth", "HIGH WIDTH");

    // Tape
    createKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, "tapeDrive", "TAPE DRIVE");
    createKnob(warmthSlider, warmthLabel, warmthValue, "warmth", "WARMTH");
    createKnob(dryWetSlider, dryWetLabel, dryWetValue, "dryWet", "DRY/WET");

    // Compressor
    createKnob(thresholdSlider, thresholdLabel, thresholdValue, "threshold", "THRESHOLD");
    createKnob(ratioSlider, ratioLabel, ratioValue, "ratio", "RATIO");
    createKnob(attackSlider, attackLabel, attackValue, "attack", "ATTACK");
    createKnob(releaseSlider, releaseLabel, releaseValue, "release", "RELEASE");
    createKnob(makeupSlider, makeupLabel, makeupValue, "makeup", "MAKEUP GAIN");

    // Limiter
    createKnob(inputGainSlider, inputGainLabel, inputGainValue, "inputGain", "INPUT GAIN");
    createKnob(truePeakSlider, truePeakLabel, truePeakValue, "truePeak", "TRUE PEAK");

    addAndMakeVisible(levelMeter);
}

SynthRitualMasteringEditor::~SynthRitualMasteringEditor()
{
    setLookAndFeel(nullptr);
}

void SynthRitualMasteringEditor::paint (juce::Graphics& g)
{
    // Fondo negro muy oscuro
    g.fillAll(juce::Colour(0xFF0a0a0a));
    
    // Footer
    auto footerArea = getLocalBounds().removeFromBottom(30);
    g.setColour(juce::Colour(0xFF1a1a1a));
    g.fillRect(footerArea);
    g.setColour(juce::Colour(0xFF888888));
    g.setFont(juce::Font(juce::FontOptions(10.0f)));
    g.drawText("● DSP Engine 64-bit / Ready", footerArea.removeFromLeft(200), juce::Justification::centredLeft);
    g.drawText("SYNTH RITUAL • VST3 / AU Mastering Chain", footerArea, juce::Justification::centredRight);
}

void SynthRitualMasteringEditor::resized()
{
    auto bounds = getLocalBounds();
    
    // Header (50px de alto)
    auto headerArea = bounds.removeFromTop(50);
    headerLabel.setBounds(headerArea.removeFromLeft(400).reduced(10, 0));
    activeButton.setBounds(headerArea.removeFromRight(120).reduced(10, 10));
    
    // Pestañas ocupan el resto menos el footer
    tabbedComp.setBounds(bounds);

    // Posicionamiento de knobs (tamaño 80x80, spacing 30)
    int knobSize = 80;
    int spacing = 30;
    int valueBoxHeight = 22;
    
    // Helper para posicionar knob + label + value
    auto positionKnob = [knobSize, spacing, valueBoxHeight](juce::Slider& slider, juce::Label& nameLabel, juce::Label& valueLabel,
                                                            int x, int y)
    {
        slider.setBounds(x, y, knobSize, knobSize);
        nameLabel.setBounds(x, y + knobSize + 5, knobSize, 15);
        valueLabel.setBounds(x + 10, y + knobSize + 22, knobSize - 20, valueBoxHeight);
    };

    // EQ (6 knobs en fila, bien espaciados)
    int eqStartX = 60;
    int eqStartY = 100;
    positionKnob(lowGainSlider, lowGainLabel, lowGainValue, eqStartX, eqStartY);
    positionKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, eqStartX + (knobSize + spacing), eqStartY);
    positionKnob(midGainSlider, midGainLabel, midGainValue, eqStartX + (knobSize + spacing) * 2, eqStartY);
    positionKnob(midFreqSlider, midFreqLabel, midFreqValue, eqStartX + (knobSize + spacing) * 3, eqStartY);
    positionKnob(highGainSlider, highGainLabel, highGainValue, eqStartX + (knobSize + spacing) * 4, eqStartY);
    positionKnob(highFreqSlider, highFreqLabel, highFreqValue, eqStartX + (knobSize + spacing) * 5, eqStartY);

    // Imager (3 knobs centrados)
    int imgStartX = 200;
    int imgStartY = 100;
    positionKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, imgStartX, imgStartY);
    positionKnob(midWidthSlider, midWidthLabel, midWidthValue, imgStartX + (knobSize + spacing) * 2, imgStartY);
    positionKnob(highWidthSlider, highWidthLabel, highWidthValue, imgStartX + (knobSize + spacing) * 4, imgStartY);

    // Tape (3 knobs centrados)
    int tapeStartX = 200;
    int tapeStartY = 100;
    positionKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, tapeStartX, tapeStartY);
    positionKnob(warmthSlider, warmthLabel, warmthValue, tapeStartX + (knobSize + spacing) * 2, tapeStartY);
    positionKnob(dryWetSlider, dryWetLabel, dryWetValue, tapeStartX + (knobSize + spacing) * 4, tapeStartY);

    // Compressor (5 knobs)
    int compStartX = 100;
    int compStartY = 100;
    positionKnob(thresholdSlider, thresholdLabel, thresholdValue, compStartX, compStartY);
    positionKnob(ratioSlider, ratioLabel, ratioValue, compStartX + (knobSize + spacing), compStartY);
    positionKnob(attackSlider, attackLabel, attackValue, compStartX + (knobSize + spacing) * 2, compStartY);
    positionKnob(releaseSlider, releaseLabel, releaseValue, compStartX + (knobSize + spacing) * 3, compStartY);
    positionKnob(makeupSlider, makeupLabel, makeupValue, compStartX + (knobSize + spacing) * 4, compStartY);

    // Limiter (2 knobs centrados)
    int limStartX = 300;
    int limStartY = 100;
    positionKnob(inputGainSlider, inputGainLabel, inputGainValue, limStartX, limStartY);
    positionKnob(truePeakSlider, truePeakLabel, truePeakValue, limStartX + (knobSize + spacing) * 2, limStartY);

    // Level Meter en footer
    auto footerArea = getLocalBounds().removeFromBottom(30);
    if (footerArea.getWidth() > 310 && footerArea.getHeight() > 10)
        levelMeter.setBounds(footerArea.removeFromRight(300).reduced(5, 5));
    else
        levelMeter.setBounds(0, 0, 0, 0);
}