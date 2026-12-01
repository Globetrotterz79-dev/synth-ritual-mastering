#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p),
      tabbedComp(juce::TabbedButtonBar::TabsAtTop)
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
    activeButton.setToggleState(true, juce::NotificationType::dontSendNotification);
    addAndMakeVisible(activeButton);

    tabbedComp.addTab("EQ Multiband", juce::Colour(0xFF00D4FF), &eqPanel, false);
    tabbedComp.addTab("Stereo Imager", juce::Colour(0xFF9D4EDD), &imagerPanel, false);
    tabbedComp.addTab("Tape Saturation", juce::Colour(0xFFFF9F1C), &tapePanel, false);
    tabbedComp.addTab("Bus Compressor", juce::Colour(0xFF2EC4B6), &compPanel, false);
    tabbedComp.addTab("Maximizer / Limiter", juce::Colour(0xFFFF006E), &limiterPanel, false);
    addAndMakeVisible(tabbedComp);

    // --- CREAR PERILLAS TAPE (Naranja) ---
    tapeDriveKnob = std::make_unique<Knob>(processorRef.parameters, "tapeDrive", "TAPE DRIVE");
    tapeDriveKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF9F1C));
    tapePanel.addAndMakeVisible(tapeDriveKnob.get());

    warmthKnob = std::make_unique<Knob>(processorRef.parameters, "warmth", "WARMTH");
    warmthKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF9F1C));
    tapePanel.addAndMakeVisible(warmthKnob.get());

    dryWetKnob = std::make_unique<Knob>(processorRef.parameters, "dryWet", "DRY / WET");
    dryWetKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF9F1C));
    tapePanel.addAndMakeVisible(dryWetKnob.get());

    // --- CREAR PERILLAS COMP (Verde) ---
    thresholdKnob = std::make_unique<Knob>(processorRef.parameters, "threshold", "THRESHOLD");
    thresholdKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(thresholdKnob.get());

    ratioKnob = std::make_unique<Knob>(processorRef.parameters, "ratio", "RATIO");
    ratioKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(ratioKnob.get());

    attackKnob = std::make_unique<Knob>(processorRef.parameters, "attack", "ATTACK");
    attackKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(attackKnob.get());

    releaseKnob = std::make_unique<Knob>(processorRef.parameters, "release", "RELEASE");
    releaseKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(releaseKnob.get());

    makeupKnob = std::make_unique<Knob>(processorRef.parameters, "makeup", "MAKEUP GAIN");
    makeupKnob->slider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(makeupKnob.get());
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
    g.drawText("DSP Engine 64-bit / Ready", footerArea.removeFromLeft(200), juce::Justification::centredLeft);
    g.drawText("SYNTH RITUAL • VST3 / AU Mastering Chain", footerArea, juce::Justification::centredRight);
}

void SynthRitualMasteringEditor::resized()
{
    auto bounds = getLocalBounds();
    auto headerArea = bounds.removeFromTop(60);
    headerLabel.setBounds(headerArea.removeFromTop(35));
    activeButton.setBounds(headerArea.removeFromRight(100).reduced(10));
    tabbedComp.setBounds(bounds);

    // Posicionar Perillas Tape (3 en fila)
    int knobSize = 80;
    int spacing = 20;
    int totalWidthTape = (knobSize * 3) + (spacing * 2);
    int startX_Tape = (tapePanel.getWidth() - totalWidthTape) / 2;
    int startY_Tape = (tapePanel.getHeight() - knobSize - 40) / 2; // Centrado vertical

    tapeDriveKnob->setBounds(startX_Tape, startY_Tape, knobSize, knobSize + 40);
    warmthKnob->setBounds(startX_Tape + knobSize + spacing, startY_Tape, knobSize, knobSize + 40);
    dryWetKnob->setBounds(startX_Tape + (knobSize + spacing) * 2, startY_Tape, knobSize, knobSize + 40);

    // Posicionar Perillas Comp (5 en fila)
    int totalWidthComp = (knobSize * 5) + (spacing * 4);
    int startX_Comp = (compPanel.getWidth() - totalWidthComp) / 2;
    int startY_Comp = (compPanel.getHeight() - knobSize - 40) / 2;

    thresholdKnob->setBounds(startX_Comp, startY_Comp, knobSize, knobSize + 40);
    ratioKnob->setBounds(startX_Comp + knobSize + spacing, startY_Comp, knobSize, knobSize + 40);
    attackKnob->setBounds(startX_Comp + (knobSize + spacing) * 2, startY_Comp, knobSize, knobSize + 40);
    releaseKnob->setBounds(startX_Comp + (knobSize + spacing) * 3, startY_Comp, knobSize, knobSize + 40);
    makeupKnob->setBounds(startX_Comp + (knobSize + spacing) * 4, startY_Comp, knobSize, knobSize + 40);
}
