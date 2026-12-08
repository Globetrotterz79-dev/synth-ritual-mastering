#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p),
      tabbedComp(juce::TabbedButtonBar::TabsAtTop),
      levelMeter(p),
      eqVisualizer(p.parameters)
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

    // TÍTULO + SUBTÍTULO DE SECCIÓN EQ
    eqSectionTitle.setText("MULTIBAND DYNAMIC PRECISION EQ", juce::NotificationType::dontSendNotification);
    eqSectionTitle.setJustificationType(juce::Justification::centredLeft);
    eqSectionTitle.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
    eqSectionTitle.setColour(juce::Label::textColourId, juce::Colour(0xFF00D4FF));
    addAndMakeVisible(eqSectionTitle);

    eqSectionSubtitle.setText("Clean Linear-Phase Filter Curves", juce::NotificationType::dontSendNotification);
    eqSectionSubtitle.setJustificationType(juce::Justification::centredLeft);
    eqSectionSubtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    eqSectionSubtitle.setColour(juce::Label::textColourId, juce::Colour(0xFF666666));
    addAndMakeVisible(eqSectionSubtitle);

    // VISUALIZADOR DE CURVA EQ
    addAndMakeVisible(eqVisualizer);

    // PANEL REDONDEADO PARA LOS KNOBS
    addAndMakeVisible(eqKnobsPanel);

    // Función auxiliar para crear knobs con valor visible
    auto createKnob = [this](juce::Slider& slider, juce::Label& nameLabel, juce::Label& valueLabel, 
                             const juce::String& paramName, const juce::String& labelText,
                             const juce::String& valueSuffix)
    {
        slider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
        slider.setRotaryParameters(juce::degreesToRadians(135.0f), juce::degreesToRadians(405.0f), true);
        slider.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
        
        slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF00D4FF));
        slider.setColour(juce::Slider::thumbColourId, juce::Colour(0xFFFFFFFF));
        
        nameLabel.setText(labelText, juce::NotificationType::dontSendNotification);
        nameLabel.setJustificationType(juce::Justification::centred);
        nameLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF888888));
        nameLabel.setFont(juce::Font(juce::FontOptions(9.0f, juce::Font::bold)));
        
        valueLabel.setJustificationType(juce::Justification::centred);
        valueLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
        valueLabel.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF111111));
        valueLabel.setColour(juce::Label::outlineColourId, juce::Colour(0xFF333333));
        valueLabel.setFont(juce::Font(juce::FontOptions(10.0f)));
        valueLabel.setOpaque(true);
        
        attachments.push_back(std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, paramName, slider));
        
        auto updater = std::make_unique<SliderValueUpdater>(valueLabel, valueSuffix);
        slider.addListener(updater.get());
        valueUpdaters.push_back(std::move(updater));
        
        valueLabel.setText(slider.getTextFromValue(slider.getValue()) + valueSuffix,
                          juce::NotificationType::dontSendNotification);
    };

    // EQ - Añadir al editor principal (no al panel)
    createKnob(lowGainSlider, lowGainLabel, lowGainValue, "lowGain", "LOW GAIN", " dB");
    addAndMakeVisible(lowGainSlider);
    addAndMakeVisible(lowGainLabel);
    addAndMakeVisible(lowGainValue);

    createKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, "lowFreq", "LOW FREQ", " Hz");
    addAndMakeVisible(lowFreqSlider);
    addAndMakeVisible(lowFreqLabel);
    addAndMakeVisible(lowFreqValue);

    createKnob(midGainSlider, midGainLabel, midGainValue, "midGain", "MID GAIN", " dB");
    addAndMakeVisible(midGainSlider);
    addAndMakeVisible(midGainLabel);
    addAndMakeVisible(midGainValue);

    createKnob(midFreqSlider, midFreqLabel, midFreqValue, "midFreq", "MID FREQ", " Hz");
    addAndMakeVisible(midFreqSlider);
    addAndMakeVisible(midFreqLabel);
    addAndMakeVisible(midFreqValue);

    createKnob(highGainSlider, highGainLabel, highGainValue, "highGain", "HIGH GAIN", " dB");
    addAndMakeVisible(highGainSlider);
    addAndMakeVisible(highGainLabel);
    addAndMakeVisible(highGainValue);

    createKnob(highFreqSlider, highFreqLabel, highFreqValue, "highFreq", "HIGH FREQ", " Hz");
    addAndMakeVisible(highFreqSlider);
    addAndMakeVisible(highFreqLabel);
    addAndMakeVisible(highFreqValue);

    // Imager
    createKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, "lowWidth", "LOW WIDTH", " %");
    addAndMakeVisible(lowWidthSlider);
    addAndMakeVisible(lowWidthLabel);
    addAndMakeVisible(lowWidthValue);

    createKnob(midWidthSlider, midWidthLabel, midWidthValue, "midWidth", "MID WIDTH", " %");
    addAndMakeVisible(midWidthSlider);
    addAndMakeVisible(midWidthLabel);
    addAndMakeVisible(midWidthValue);

    createKnob(highWidthSlider, highWidthLabel, highWidthValue, "highWidth", "HIGH WIDTH", " %");
    addAndMakeVisible(highWidthSlider);
    addAndMakeVisible(highWidthLabel);
    addAndMakeVisible(highWidthValue);

    // Tape
    createKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, "tapeDrive", "TAPE DRIVE", " %");
    addAndMakeVisible(tapeDriveSlider);
    addAndMakeVisible(tapeDriveLabel);
    addAndMakeVisible(tapeDriveValue);

    createKnob(warmthSlider, warmthLabel, warmthValue, "warmth", "WARMTH", " %");
    addAndMakeVisible(warmthSlider);
    addAndMakeVisible(warmthLabel);
    addAndMakeVisible(warmthValue);

    createKnob(dryWetSlider, dryWetLabel, dryWetValue, "dryWet", "DRY/WET", " %");
    addAndMakeVisible(dryWetSlider);
    addAndMakeVisible(dryWetLabel);
    addAndMakeVisible(dryWetValue);

    // Compressor
    createKnob(thresholdSlider, thresholdLabel, thresholdValue, "threshold", "THRESHOLD", " dB");
    addAndMakeVisible(thresholdSlider);
    addAndMakeVisible(thresholdLabel);
    addAndMakeVisible(thresholdValue);

    createKnob(ratioSlider, ratioLabel, ratioValue, "ratio", "RATIO", " :1");
    addAndMakeVisible(ratioSlider);
    addAndMakeVisible(ratioLabel);
    addAndMakeVisible(ratioValue);

    createKnob(attackSlider, attackLabel, attackValue, "attack", "ATTACK", " ms");
    addAndMakeVisible(attackSlider);
    addAndMakeVisible(attackLabel);
    addAndMakeVisible(attackValue);

    createKnob(releaseSlider, releaseLabel, releaseValue, "release", "RELEASE", " ms");
    addAndMakeVisible(releaseSlider);
    addAndMakeVisible(releaseLabel);
    addAndMakeVisible(releaseValue);

    createKnob(makeupSlider, makeupLabel, makeupValue, "makeup", "MAKEUP GAIN", " dB");
    addAndMakeVisible(makeupSlider);
    addAndMakeVisible(makeupLabel);
    addAndMakeVisible(makeupValue);

    // Limiter
    createKnob(inputGainSlider, inputGainLabel, inputGainValue, "inputGain", "INPUT GAIN", " dB");
    addAndMakeVisible(inputGainSlider);
    addAndMakeVisible(inputGainLabel);
    addAndMakeVisible(inputGainValue);

    createKnob(truePeakSlider, truePeakLabel, truePeakValue, "truePeak", "TRUE PEAK", " dB");
    addAndMakeVisible(truePeakSlider);
    addAndMakeVisible(truePeakLabel);
    addAndMakeVisible(truePeakValue);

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
    
    // Header
    auto headerArea = bounds.removeFromTop(50);
    headerLabel.setBounds(headerArea.removeFromLeft(400).reduced(10, 0));
    activeButton.setBounds(headerArea.removeFromRight(120).reduced(10, 10));
    
    // Pestañas
    tabbedComp.setBounds(bounds);

    // ===== LAYOUT DE LA PESTAÑA EQ (coordenadas absolutas) =====
    // Título + subtítulo
    eqSectionTitle.setBounds(20, 70, 360, 25);
    eqSectionSubtitle.setBounds(385, 72, 400, 22);

    // Visualizador de curva
    eqVisualizer.setBounds(20, 110, 960, 200);

    // Panel redondeado de knobs
    eqKnobsPanel.setBounds(20, 330, 960, 180);

    // ===== Posicionamiento de knobs =====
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

    // EQ - dentro del panel redondeado (coordenadas absolutas)
    int eqStartX = 70;
    int eqStartY = 360;
    positionKnob(lowGainSlider, lowGainLabel, lowGainValue, eqStartX, eqStartY);
    positionKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, eqStartX + (knobSize + spacing), eqStartY);
    positionKnob(midGainSlider, midGainLabel, midGainValue, eqStartX + (knobSize + spacing) * 2, eqStartY);
    positionKnob(midFreqSlider, midFreqLabel, midFreqValue, eqStartX + (knobSize + spacing) * 3, eqStartY);
    positionKnob(highGainSlider, highGainLabel, highGainValue, eqStartX + (knobSize + spacing) * 4, eqStartY);
    positionKnob(highFreqSlider, highFreqLabel, highFreqValue, eqStartX + (knobSize + spacing) * 5, eqStartY);

    // Imager
    int imgStartX = 250;
    int imgStartY = 150;
    positionKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, imgStartX, imgStartY);
    positionKnob(midWidthSlider, midWidthLabel, midWidthValue, imgStartX + (knobSize + spacing) * 2, imgStartY);
    positionKnob(highWidthSlider, highWidthLabel, highWidthValue, imgStartX + (knobSize + spacing) * 4, imgStartY);

    // Tape
    int tapeStartX = 250;
    int tapeStartY = 150;
    positionKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, tapeStartX, tapeStartY);
    positionKnob(warmthSlider, warmthLabel, warmthValue, tapeStartX + (knobSize + spacing) * 2, tapeStartY);
    positionKnob(dryWetSlider, dryWetLabel, dryWetValue, tapeStartX + (knobSize + spacing) * 4, tapeStartY);

    // Compressor
    int compStartX = 150;
    int compStartY = 150;
    positionKnob(thresholdSlider, thresholdLabel, thresholdValue, compStartX, compStartY);
    positionKnob(ratioSlider, ratioLabel, ratioValue, compStartX + (knobSize + spacing), compStartY);
    positionKnob(attackSlider, attackLabel, attackValue, compStartX + (knobSize + spacing) * 2, compStartY);
    positionKnob(releaseSlider, releaseLabel, releaseValue, compStartX + (knobSize + spacing) * 3, compStartY);
    positionKnob(makeupSlider, makeupLabel, makeupValue, compStartX + (knobSize + spacing) * 4, compStartY);

    // Limiter
    int limStartX = 350;
    int limStartY = 150;
    positionKnob(inputGainSlider, inputGainLabel, inputGainValue, limStartX, limStartY);
    positionKnob(truePeakSlider, truePeakLabel, truePeakValue, limStartX + (knobSize + spacing) * 2, limStartY);

    // Level Meter en footer
    auto footerArea = getLocalBounds().removeFromBottom(30);
    if (footerArea.getWidth() > 310 && footerArea.getHeight() > 10)
        levelMeter.setBounds(footerArea.removeFromRight(300).reduced(5, 5));
    else
        levelMeter.setBounds(0, 0, 0, 0);
}