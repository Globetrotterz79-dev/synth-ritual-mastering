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

    // PESTAÑAS
    tabbedComp.setColour(juce::TabbedComponent::backgroundColourId, juce::Colour(0xFF0a0a0a));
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
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setRotaryParameters(juce::degreesToRadians(135.0f), juce::degreesToRadians(405.0f), true);
        slider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        
        // COLORES DEL KNOB (arco azul cian, indicador blanco)
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF00D4FF));
        slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFFFFFFF));
        
        nameLabel.setText(labelText, juce::NotificationType::dontSendNotification);
        nameLabel.setJustificationType(juce::Justification::centred);
        nameLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF888888));
        nameLabel.setFont(juce::Font(juce::FontOptions(9.0f, juce::Font::bold)));
        
        // CAJA DE VALOR OSCURA (como en las fotos de referencia)
        valueLabel.setJustificationType(juce::Justification::centred);
        valueLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
        valueLabel.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF111111));
        valueLabel.setColour(juce::Label::outlineColourId, juce::Colour(0xFF333333));
        valueLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
        valueLabel.setOpaque(true);
        
        attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, paramName, slider));
    };

    // EQ - Añadir al eqPanel
    createKnob(lowGainSlider, lowGainLabel, lowGainValue, "lowGain", "LOW GAIN");
    eqPanel.addAndMakeVisible(lowGainSlider);
    eqPanel.addAndMakeVisible(lowGainLabel);
    eqPanel.addAndMakeVisible(lowGainValue);

    createKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, "lowFreq", "LOW FREQ");
    eqPanel.addAndMakeVisible(lowFreqSlider);
    eqPanel.addAndMakeVisible(lowFreqLabel);
    eqPanel.addAndMakeVisible(lowFreqValue);

    createKnob(midGainSlider, midGainLabel, midGainValue, "midGain", "MID GAIN");
    eqPanel.addAndMakeVisible(midGainSlider);
    eqPanel.addAndMakeVisible(midGainLabel);
    eqPanel.addAndMakeVisible(midGainValue);

    createKnob(midFreqSlider, midFreqLabel, midFreqValue, "midFreq", "MID FREQ");
    eqPanel.addAndMakeVisible(midFreqSlider);
    eqPanel.addAndMakeVisible(midFreqLabel);
    eqPanel.addAndMakeVisible(midFreqValue);

    createKnob(highGainSlider, highGainLabel, highGainValue, "highGain", "HIGH GAIN");
    eqPanel.addAndMakeVisible(highGainSlider);
    eqPanel.addAndMakeVisible(highGainLabel);
    eqPanel.addAndMakeVisible(highGainValue);

    createKnob(highFreqSlider, highFreqLabel, highFreqValue, "highFreq", "HIGH FREQ");
    eqPanel.addAndMakeVisible(highFreqSlider);
    eqPanel.addAndMakeVisible(highFreqLabel);
    eqPanel.addAndMakeVisible(highFreqValue);

    // Imager - Añadir al imagerPanel
    createKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, "lowWidth", "LOW WIDTH");
    imagerPanel.addAndMakeVisible(lowWidthSlider);
    imagerPanel.addAndMakeVisible(lowWidthLabel);
    imagerPanel.addAndMakeVisible(lowWidthValue);

    createKnob(midWidthSlider, midWidthLabel, midWidthValue, "midWidth", "MID WIDTH");
    imagerPanel.addAndMakeVisible(midWidthSlider);
    imagerPanel.addAndMakeVisible(midWidthLabel);
    imagerPanel.addAndMakeVisible(midWidthValue);

    createKnob(highWidthSlider, highWidthLabel, highWidthValue, "highWidth", "HIGH WIDTH");
    imagerPanel.addAndMakeVisible(highWidthSlider);
    imagerPanel.addAndMakeVisible(highWidthLabel);
    imagerPanel.addAndMakeVisible(highWidthValue);

    // Tape - Añadir al tapePanel
    createKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, "tapeDrive", "TAPE DRIVE");
    tapePanel.addAndMakeVisible(tapeDriveSlider);
    tapePanel.addAndMakeVisible(tapeDriveLabel);
    tapePanel.addAndMakeVisible(tapeDriveValue);

    createKnob(warmthSlider, warmthLabel, warmthValue, "warmth", "WARMTH");
    tapePanel.addAndMakeVisible(warmthSlider);
    tapePanel.addAndMakeVisible(warmthLabel);
    tapePanel.addAndMakeVisible(warmthValue);

    createKnob(dryWetSlider, dryWetLabel, dryWetValue, "dryWet", "DRY/WET");
    tapePanel.addAndMakeVisible(dryWetSlider);
    tapePanel.addAndMakeVisible(dryWetLabel);
    tapePanel.addAndMakeVisible(dryWetValue);

    // Compressor - Añadir al compPanel
    createKnob(thresholdSlider, thresholdLabel, thresholdValue, "threshold", "THRESHOLD");
    compPanel.addAndMakeVisible(thresholdSlider);
    compPanel.addAndMakeVisible(thresholdLabel);
    compPanel.addAndMakeVisible(thresholdValue);

    createKnob(ratioSlider, ratioLabel, ratioValue, "ratio", "RATIO");
    compPanel.addAndMakeVisible(ratioSlider);
    compPanel.addAndMakeVisible(ratioLabel);
    compPanel.addAndMakeVisible(ratioValue);

    createKnob(attackSlider, attackLabel, attackValue, "attack", "ATTACK");
    compPanel.addAndMakeVisible(attackSlider);
    compPanel.addAndMakeVisible(attackLabel);
    compPanel.addAndMakeVisible(attackValue);

    createKnob(releaseSlider, releaseLabel, releaseValue, "release", "RELEASE");
    compPanel.addAndMakeVisible(releaseSlider);
    compPanel.addAndMakeVisible(releaseLabel);
    compPanel.addAndMakeVisible(releaseValue);

    createKnob(makeupSlider, makeupLabel, makeupValue, "makeup", "MAKEUP GAIN");
    compPanel.addAndMakeVisible(makeupSlider);
    compPanel.addAndMakeVisible(makeupLabel);
    compPanel.addAndMakeVisible(makeupValue);

    // Limiter - Añadir al limiterPanel
    createKnob(inputGainSlider, inputGainLabel, inputGainValue, "inputGain", "INPUT GAIN");
    limiterPanel.addAndMakeVisible(inputGainSlider);
    limiterPanel.addAndMakeVisible(inputGainLabel);
    limiterPanel.addAndMakeVisible(inputGainValue);

    createKnob(truePeakSlider, truePeakLabel, truePeakValue, "truePeak", "TRUE PEAK");
    limiterPanel.addAndMakeVisible(truePeakSlider);
    limiterPanel.addAndMakeVisible(truePeakLabel);
    limiterPanel.addAndMakeVisible(truePeakValue);

    addAndMakeVisible(levelMeter);
}

SynthRitualMasteringEditor::~SynthRitualMasteringEditor()
{
    setLookAndFeel(nullptr);
}

void SynthRitualMasteringEditor::paint (juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xFF0a0a0a));
    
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
    
    auto headerArea = bounds.removeFromTop(50);
    headerLabel.setBounds(headerArea.removeFromLeft(400).reduced(10, 0));
    activeButton.setBounds(headerArea.removeFromRight(120).reduced(10, 10));
    
    tabbedComp.setBounds(bounds);

    int knobSize = 80;
    int spacing = 30;
    int valueBoxHeight = 22;
    
    auto positionKnob = [knobSize, spacing, valueBoxHeight](juce::Slider& slider, juce::Label& nameLabel, juce::Label& valueLabel,
                                                            int x, int y)
    {
        slider.setBounds(x, y, knobSize, knobSize);
        nameLabel.setBounds(x, y + knobSize + 5, knobSize, 15);
        valueLabel.setBounds(x + 10, y + knobSize + 22, knobSize - 20, valueBoxHeight);
    };

    // EQ (6 knobs en fila) - dentro del eqPanel
    int eqStartX = 60;
    int eqStartY = 100;
    positionKnob(lowGainSlider, lowGainLabel, lowGainValue, eqStartX, eqStartY);
    positionKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, eqStartX + (knobSize + spacing), eqStartY);
    positionKnob(midGainSlider, midGainLabel, midGainValue, eqStartX + (knobSize + spacing) * 2, eqStartY);
    positionKnob(midFreqSlider, midFreqLabel, midFreqValue, eqStartX + (knobSize + spacing) * 3, eqStartY);
    positionKnob(highGainSlider, highGainLabel, highGainValue, eqStartX + (knobSize + spacing) * 4, eqStartY);
    positionKnob(highFreqSlider, highFreqLabel, highFreqValue, eqStartX + (knobSize + spacing) * 5, eqStartY);

    // Imager (3 knobs) - dentro del imagerPanel
    int imgStartX = 200;
    int imgStartY = 100;
    positionKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, imgStartX, imgStartY);
    positionKnob(midWidthSlider, midWidthLabel, midWidthValue, imgStartX + (knobSize + spacing) * 2, imgStartY);
    positionKnob(highWidthSlider, highWidthLabel, highWidthValue, imgStartX + (knobSize + spacing) * 4, imgStartY);

    // Tape (3 knobs) - dentro del tapePanel
    int tapeStartX = 200;
    int tapeStartY = 100;
    positionKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, tapeStartX, tapeStartY);
    positionKnob(warmthSlider, warmthLabel, warmthValue, tapeStartX + (knobSize + spacing) * 2, tapeStartY);
    positionKnob(dryWetSlider, dryWetLabel, dryWetValue, tapeStartX + (knobSize + spacing) * 4, tapeStartY);

    // Compressor (5 knobs) - dentro del compPanel
    int compStartX = 100;
    int compStartY = 100;
    positionKnob(thresholdSlider, thresholdLabel, thresholdValue, compStartX, compStartY);
    positionKnob(ratioSlider, ratioLabel, ratioValue, compStartX + (knobSize + spacing), compStartY);
    positionKnob(attackSlider, attackLabel, attackValue, compStartX + (knobSize + spacing) * 2, compStartY);
    positionKnob(releaseSlider, releaseLabel, releaseValue, compStartX + (knobSize + spacing) * 3, compStartY);
    positionKnob(makeupSlider, makeupLabel, makeupValue, compStartX + (knobSize + spacing) * 4, compStartY);

    // Limiter (2 knobs) - dentro del limiterPanel
    int limStartX = 300;
    int limStartY = 100;
    positionKnob(inputGainSlider, inputGainLabel, inputGainValue, limStartX, limStartY);
    positionKnob(truePeakSlider, truePeakLabel, truePeakValue, limStartX + (knobSize + spacing) * 2, limStartY);

    auto footerArea = getLocalBounds().removeFromBottom(30);
    if (footerArea.getWidth() > 310 && footerArea.getHeight() > 10)
        levelMeter.setBounds(footerArea.removeFromRight(300).reduced(5, 5));
    else
        levelMeter.setBounds(0, 0, 0, 0);
}