#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p),
      tabbedComp(juce::TabbedButtonBar::TabsAtTop),
      levelMeter(p) // NUEVO: Inicializar el medidor
{
    setLookAndFeel(&customLookAndFeel);
    setSize (800, 500);
    setResizable (true, true);

    headerLabel.setText("SYNTH RITUAL • MASTERING SUITE", juce::NotificationType::dontSendNotification);
    headerLabel.setJustificationType(juce::Justification::centred);
    headerLabel.setFont(juce::Font(juce::FontOptions(20.0f, juce::Font::bold)));
    headerLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
    addAndMakeVisible(headerLabel);

    activeButton.setButtonText("ACTIVE");
    addAndMakeVisible(activeButton);

    activeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "active", activeButton);

    tabbedComp.addTab("EQ Multiband", juce::Colour(0xFF00D4FF), &eqPanel, false);
    tabbedComp.addTab("Stereo Imager", juce::Colour(0xFF9D4EDD), &imagerPanel, false);
    tabbedComp.addTab("Tape Saturation", juce::Colour(0xFFFF9F1C), &tapePanel, false);
    tabbedComp.addTab("Bus Compressor", juce::Colour(0xFF2EC4B6), &compPanel, false);
    tabbedComp.addTab("Maximizer / Limiter", juce::Colour(0xFFFF006E), &limiterPanel, false);
    addAndMakeVisible(tabbedComp);

    // NUEVO: Añadir el medidor a la interfaz
    addAndMakeVisible(levelMeter);

    // EQ (Azul)
    lowGainKnob = std::make_unique<Knob>(processorRef.parameters, "lowGain", "LOW GAIN");
    lowGainKnob->setColour(juce::Colour(0xFF00D4FF));
    eqPanel.addAndMakeVisible(lowGainKnob.get());
    lowFreqKnob = std::make_unique<Knob>(processorRef.parameters, "lowFreq", "LOW FREQ");
    lowFreqKnob->setColour(juce::Colour(0xFF00D4FF));
    eqPanel.addAndMakeVisible(lowFreqKnob.get());
    midGainKnob = std::make_unique<Knob>(processorRef.parameters, "midGain", "MID GAIN");
    midGainKnob->setColour(juce::Colour(0xFF00D4FF));
    eqPanel.addAndMakeVisible(midGainKnob.get());
    midFreqKnob = std::make_unique<Knob>(processorRef.parameters, "midFreq", "MID FREQ");
    midFreqKnob->setColour(juce::Colour(0xFF00D4FF));
    eqPanel.addAndMakeVisible(midFreqKnob.get());
    highGainKnob = std::make_unique<Knob>(processorRef.parameters, "highGain", "HIGH GAIN");
    highGainKnob->setColour(juce::Colour(0xFF00D4FF));
    eqPanel.addAndMakeVisible(highGainKnob.get());
    highFreqKnob = std::make_unique<Knob>(processorRef.parameters, "highFreq", "HIGH FREQ");
    highFreqKnob->setColour(juce::Colour(0xFF00D4FF));
    eqPanel.addAndMakeVisible(highFreqKnob.get());

    // Imager (Morado)
    lowWidthKnob = std::make_unique<Knob>(processorRef.parameters, "lowWidth", "LOW WIDTH");
    lowWidthKnob->setColour(juce::Colour(0xFF9D4EDD));
    imagerPanel.addAndMakeVisible(lowWidthKnob.get());
    midWidthKnob = std::make_unique<Knob>(processorRef.parameters, "midWidth", "MID WIDTH");
    midWidthKnob->setColour(juce::Colour(0xFF9D4EDD));
    imagerPanel.addAndMakeVisible(midWidthKnob.get());
    highWidthKnob = std::make_unique<Knob>(processorRef.parameters, "highWidth", "HIGH WIDTH");
    highWidthKnob->setColour(juce::Colour(0xFF9D4EDD));
    imagerPanel.addAndMakeVisible(highWidthKnob.get());

    // Tape (Naranja)
    tapeDriveKnob = std::make_unique<Knob>(processorRef.parameters, "tapeDrive", "TAPE DRIVE");
    tapeDriveKnob->setColour(juce::Colour(0xFFFF9F1C));
    tapePanel.addAndMakeVisible(tapeDriveKnob.get());
    warmthKnob = std::make_unique<Knob>(processorRef.parameters, "warmth", "WARMTH");
    warmthKnob->setColour(juce::Colour(0xFFFF9F1C));
    tapePanel.addAndMakeVisible(warmthKnob.get());
    dryWetKnob = std::make_unique<Knob>(processorRef.parameters, "dryWet", "DRY / WET");
    dryWetKnob->setColour(juce::Colour(0xFFFF9F1C));
    tapePanel.addAndMakeVisible(dryWetKnob.get());

    // Comp (Verde)
    thresholdKnob = std::make_unique<Knob>(processorRef.parameters, "threshold", "THRESHOLD");
    thresholdKnob->setColour(juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(thresholdKnob.get());
    ratioKnob = std::make_unique<Knob>(processorRef.parameters, "ratio", "RATIO");
    ratioKnob->setColour(juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(ratioKnob.get());
    attackKnob = std::make_unique<Knob>(processorRef.parameters, "attack", "ATTACK");
    attackKnob->setColour(juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(attackKnob.get());
    releaseKnob = std::make_unique<Knob>(processorRef.parameters, "release", "RELEASE");
    releaseKnob->setColour(juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(releaseKnob.get());
    makeupKnob = std::make_unique<Knob>(processorRef.parameters, "makeup", "MAKEUP GAIN");
    makeupKnob->setColour(juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(makeupKnob.get());

    // Limiter (Rosa)
    inputGainKnob = std::make_unique<Knob>(processorRef.parameters, "inputGain", "INPUT GAIN");
    inputGainKnob->setColour(juce::Colour(0xFFFF006E));
    limiterPanel.addAndMakeVisible(inputGainKnob.get());
    truePeakKnob = std::make_unique<Knob>(processorRef.parameters, "truePeak", "TRUE PEAK");
    truePeakKnob->setColour(juce::Colour(0xFFFF006E));
    limiterPanel.addAndMakeVisible(truePeakKnob.get());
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
    g.drawText("SYNTH RITUAL • VST3 / AU Mastering Chain", footerArea.removeFromLeft(200), juce::Justification::centredLeft);
    g.drawText("DSP Engine 64-bit / Ready", footerArea, juce::Justification::centredRight);
}

void SynthRitualMasteringEditor::resized()
{
    auto bounds = getLocalBounds();
    
    // 1. Header y Botón Active
    auto headerArea = bounds.removeFromTop(60);
    headerLabel.setBounds(headerArea.removeFromTop(35));
    activeButton.setBounds(headerArea.removeFromRight(100).reduced(10));
    
    // 2. Área principal para las pestañas
    tabbedComp.setBounds(bounds);
    
    // 3. Medidor en el footer (con protección para no romperse si la ventana es muy pequeña)
    auto footerArea = getLocalBounds().removeFromBottom(30);
    if (footerArea.getWidth() > 310 && footerArea.getHeight() > 10)
    {
        levelMeter.setBounds(footerArea.removeFromRight(300).reduced(5, 5));
    }
    else
    {
        levelMeter.setBounds(0, 0, 0, 0); // Ocultar si no hay espacio
    }

    // 4. Posicionamiento de los Knobs (Usamos el área de las pestañas, que siempre es estable)
    int knobSize = 80;
    int spacing = 20;
    int knobHeight = knobSize + 40;
    
    // Usamos los bounds del tabbedComp en lugar de los paneles individuales para evitar crashes
    auto tabArea = tabbedComp.getBounds();
    int startX = (tabArea.getWidth() - ((knobSize * 3) + (spacing * 2))) / 2;
    int startY = (tabArea.getHeight() - ((knobHeight * 2) + spacing)) / 2;
    
    // Aseguramos que no haya coordenadas negativas
    if (startX < 0) startX = 10;
    if (startY < 0) startY = 10;

    // EQ
    lowGainKnob->setBounds(startX, startY, knobSize, knobHeight);
    lowFreqKnob->setBounds(startX + knobSize + spacing, startY, knobSize, knobHeight);
    midGainKnob->setBounds(startX + (knobSize + spacing) * 2, startY, knobSize, knobHeight);
    midFreqKnob->setBounds(startX, startY + knobHeight + spacing, knobSize, knobHeight);
    highGainKnob->setBounds(startX + knobSize + spacing, startY + knobHeight + spacing, knobSize, knobHeight);
    highFreqKnob->setBounds(startX + (knobSize + spacing) * 2, startY + knobHeight + spacing, knobSize, knobHeight);

    // Imager
    lowWidthKnob->setBounds(startX, startY, knobSize, knobHeight);
    midWidthKnob->setBounds(startX + knobSize + spacing, startY, knobSize, knobHeight);
    highWidthKnob->setBounds(startX + (knobSize + spacing) * 2, startY, knobSize, knobHeight);

    // Tape
    tapeDriveKnob->setBounds(startX, startY, knobSize, knobHeight);
    warmthKnob->setBounds(startX + knobSize + spacing, startY, knobSize, knobHeight);
    dryWetKnob->setBounds(startX + (knobSize + spacing) * 2, startY, knobSize, knobHeight);

    // Comp (5 knobs)
    int totalWidthComp = (knobSize * 5) + (spacing * 4);
    int startX_Comp = (tabArea.getWidth() - totalWidthComp) / 2;
    if (startX_Comp < 0) startX_Comp = 10;
    
    thresholdKnob->setBounds(startX_Comp, startY, knobSize, knobHeight);
    ratioKnob->setBounds(startX_Comp + knobSize + spacing, startY, knobSize, knobHeight);
    attackKnob->setBounds(startX_Comp + (knobSize + spacing) * 2, startY, knobSize, knobHeight);
    releaseKnob->setBounds(startX_Comp + (knobSize + spacing) * 3, startY, knobSize, knobHeight);
    makeupKnob->setBounds(startX_Comp + (knobSize + spacing) * 4, startY, knobSize, knobHeight);

    // Limiter (2 knobs)
    int totalWidthLimiter = (knobSize * 2) + spacing;
    int startX_Limiter = (tabArea.getWidth() - totalWidthLimiter) / 2;
    if (startX_Limiter < 0) startX_Limiter = 10;
    
    inputGainKnob->setBounds(startX_Limiter, startY, knobSize, knobHeight);
    truePeakKnob->setBounds(startX_Limiter + knobSize + spacing, startY, knobSize, knobHeight);
}