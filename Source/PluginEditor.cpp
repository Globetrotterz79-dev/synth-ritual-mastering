#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p),
      tabbedComp(juce::TabbedButtonBar::TabsAtTop),
      levelMeter(p),
      eqVisualizer(p.parameters),
      spectrumAnalyzerComponent(p.spectrumAnalyzer),
      busCompressorComponent(p),
      limiterComponent(p)
{
    setLookAndFeel(&customLookAndFeel);
    setSize (1000, 760);
    setResizable (true, true);

    // HEADER
    headerLabel.setText("SYNTH RITUAL | MASTERING SUITE", juce::NotificationType::dontSendNotification);
    headerLabel.setJustificationType(juce::Justification::centredLeft);
    headerLabel.setFont(juce::Font(juce::FontOptions(16.0f, juce::Font::bold)));
    headerLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
    addAndMakeVisible(headerLabel);

    activeButton.setButtonText("ACTIVE");
    activeButton.setClickingTogglesState(true);
    activeButton.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF00FF88));
    activeButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF888888));
    activeButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF1a1a1a));
    activeButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF1a1a1a));
    addAndMakeVisible(activeButton);
    activeAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "active", activeButton);

    // PESTAÑAS (negro puro para que la línea activa sea invisible)
    tabbedComp.setColour(juce::TabbedComponent::backgroundColourId, juce::Colour(0xFF0a0a0a));
    tabbedComp.addTab("EQ Multiband", juce::Colour(0xFF000000), &eqPanel, false);
    tabbedComp.addTab("Stereo Imager", juce::Colour(0xFF000000), &imagerPanel, false);
    tabbedComp.addTab("Tape Saturation", juce::Colour(0xFF000000), &tapePanel, false);
    tabbedComp.addTab("Bus Compressor", juce::Colour(0xFF000000), &compPanel, false);
    tabbedComp.addTab("Maximizer / Limiter", juce::Colour(0xFF000000), &limiterPanel, false);
    addAndMakeVisible(tabbedComp);
    
    // ===== EQ: título, subtítulo, botón ACTIVE, visualizador, panel de knobs =====
    eqSectionTitle.setText("MULTIBAND DYNAMIC PRECISION EQ", juce::NotificationType::dontSendNotification);
    eqSectionTitle.setJustificationType(juce::Justification::centredLeft);
    eqSectionTitle.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
    eqSectionTitle.setColour(juce::Label::textColourId, juce::Colour(0xFF00D4FF));
    eqPanel.addAndMakeVisible(eqSectionTitle);

    eqSectionSubtitle.setText("Clean Linear-Phase Filter Curves", juce::NotificationType::dontSendNotification);
    eqSectionSubtitle.setJustificationType(juce::Justification::centredLeft);
    eqSectionSubtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    eqSectionSubtitle.setColour(juce::Label::textColourId, juce::Colour(0xFF666666));
    eqPanel.addAndMakeVisible(eqSectionSubtitle);

    // Botón ACTIVE de la EQ
    eqActiveBtn.setButtonText("ACTIVE");
    eqActiveBtn.setClickingTogglesState(true);
    eqActiveBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF000000));
    eqActiveBtn.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF888888));
    eqActiveBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF00FF88));
    eqActiveBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF222222));
    eqPanel.addAndMakeVisible(eqActiveBtn);
    eqActiveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "eqActive", eqActiveBtn);

    eqPanel.addAndMakeVisible(eqVisualizer);
    eqPanel.addAndMakeVisible(eqKnobsPanel);

    // Función auxiliar para crear knobs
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

    // EQ
    createKnob(lowGainSlider, lowGainLabel, lowGainValue, "lowGain", "LOW GAIN", " dB");
    eqKnobsPanel.addAndMakeVisible(lowGainSlider);
    eqKnobsPanel.addAndMakeVisible(lowGainLabel);
    eqKnobsPanel.addAndMakeVisible(lowGainValue);

    createKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, "lowFreq", "LOW FREQ", " Hz");
    eqKnobsPanel.addAndMakeVisible(lowFreqSlider);
    eqKnobsPanel.addAndMakeVisible(lowFreqLabel);
    eqKnobsPanel.addAndMakeVisible(lowFreqValue);

    createKnob(midGainSlider, midGainLabel, midGainValue, "midGain", "MID GAIN", " dB");
    eqKnobsPanel.addAndMakeVisible(midGainSlider);
    eqKnobsPanel.addAndMakeVisible(midGainLabel);
    eqKnobsPanel.addAndMakeVisible(midGainValue);

    createKnob(midFreqSlider, midFreqLabel, midFreqValue, "midFreq", "MID FREQ", " Hz");
    eqKnobsPanel.addAndMakeVisible(midFreqSlider);
    eqKnobsPanel.addAndMakeVisible(midFreqLabel);
    eqKnobsPanel.addAndMakeVisible(midFreqValue);

    createKnob(highGainSlider, highGainLabel, highGainValue, "highGain", "HIGH GAIN", " dB");
    eqKnobsPanel.addAndMakeVisible(highGainSlider);
    eqKnobsPanel.addAndMakeVisible(highGainLabel);
    eqKnobsPanel.addAndMakeVisible(highGainValue);

    createKnob(highFreqSlider, highFreqLabel, highFreqValue, "highFreq", "HIGH FREQ", " Hz");
    eqKnobsPanel.addAndMakeVisible(highFreqSlider);
    eqKnobsPanel.addAndMakeVisible(highFreqLabel);
    eqKnobsPanel.addAndMakeVisible(highFreqValue);

    // ===== NUEVO: Perillas de Q (Ancho de banda) =====
    createKnob(lowQSlider, lowQLabel, lowQValue, "lowQ", "LOW Q", "");
    eqKnobsPanel.addAndMakeVisible(lowQSlider);
    eqKnobsPanel.addAndMakeVisible(lowQLabel);
    eqKnobsPanel.addAndMakeVisible(lowQValue);

    createKnob(midQSlider, midQLabel, midQValue, "midQ", "MID Q", "");
    eqKnobsPanel.addAndMakeVisible(midQSlider);
    eqKnobsPanel.addAndMakeVisible(midQLabel);
    eqKnobsPanel.addAndMakeVisible(midQValue);

    createKnob(highQSlider, highQLabel, highQValue, "highQ", "HIGH Q", "");
    eqKnobsPanel.addAndMakeVisible(highQSlider);
    eqKnobsPanel.addAndMakeVisible(highQLabel);
    eqKnobsPanel.addAndMakeVisible(highQValue);

    // ===== IMAGER: título, subtítulo, perillas, tarjetas, botón ACTIVE =====
    imagerSectionTitle.setText("MULTIBAND STEREO IMAGER", juce::NotificationType::dontSendNotification);
    imagerSectionTitle.setJustificationType(juce::Justification::centredLeft);
    imagerSectionTitle.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
    imagerSectionTitle.setColour(juce::Label::textColourId, juce::Colour(0xFF9D4EDD));
    imagerPanel.addAndMakeVisible(imagerSectionTitle);

    imagerSectionSubtitle.setText("Frequency-Dependent Width Control", juce::NotificationType::dontSendNotification);
    imagerSectionSubtitle.setJustificationType(juce::Justification::centredLeft);
    imagerSectionSubtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    imagerSectionSubtitle.setColour(juce::Label::textColourId, juce::Colour(0xFF666666));
    imagerPanel.addAndMakeVisible(imagerSectionSubtitle);

    // Imager knobs
    createKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, "lowWidth", "LOW WIDTH", " %");
    imagerPanel.addAndMakeVisible(lowWidthSlider);
    imagerPanel.addAndMakeVisible(lowWidthLabel);
    imagerPanel.addAndMakeVisible(lowWidthValue);

    createKnob(midWidthSlider, midWidthLabel, midWidthValue, "midWidth", "MID WIDTH", " %");
    imagerPanel.addAndMakeVisible(midWidthSlider);
    imagerPanel.addAndMakeVisible(midWidthLabel);
    imagerPanel.addAndMakeVisible(midWidthValue);

    createKnob(highWidthSlider, highWidthLabel, highWidthValue, "highWidth", "HIGH WIDTH", " %");
    imagerPanel.addAndMakeVisible(highWidthSlider);
    imagerPanel.addAndMakeVisible(highWidthLabel);
    imagerPanel.addAndMakeVisible(highWidthValue);

    // Cambiar color de las perillas del Imager a morado
    lowWidthSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF9D4EDD));
    midWidthSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF9D4EDD));
    highWidthSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF9D4EDD));

    // Conectar los sliders reales al componente visual del imager
    stereoImagerComponent.setSliders(&lowWidthSlider, &midWidthSlider, &highWidthSlider);

    // Componente visual del imager (tarjetas)
    imagerPanel.addAndMakeVisible(stereoImagerComponent);

    // Botón ACTIVE del Stereo Imager
    imagerActiveBtn.setButtonText("ACTIVE");
    imagerActiveBtn.setClickingTogglesState(true);
    imagerActiveBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF000000));
    imagerActiveBtn.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF888888));
    imagerActiveBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF9D4EDD));
    imagerActiveBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF222222));
    imagerPanel.addAndMakeVisible(imagerActiveBtn);
    imagerActiveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "imagerActive", imagerActiveBtn);

    // ===== TAPE SATURATION =====
    tapeSectionTitle.setText("VINTAGE TAPE SATURATOR", juce::NotificationType::dontSendNotification);
    tapeSectionTitle.setJustificationType(juce::Justification::centredLeft);
    tapeSectionTitle.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
    tapeSectionTitle.setColour(juce::Label::textColourId, juce::Colour(0xFFFF6B00));
    tapePanel.addAndMakeVisible(tapeSectionTitle);

    tapeSectionSubtitle.setText("Asymmetric Bias & Harmonic Warmth", juce::NotificationType::dontSendNotification);
    tapeSectionSubtitle.setJustificationType(juce::Justification::centredLeft);
    tapeSectionSubtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    tapeSectionSubtitle.setColour(juce::Label::textColourId, juce::Colour(0xFF666666));
    tapePanel.addAndMakeVisible(tapeSectionSubtitle);

    // Botón ACTIVE de la Tape Saturation
    tapeActiveBtn.setButtonText("ACTIVE");
    tapeActiveBtn.setClickingTogglesState(true);
    tapeActiveBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF000000));
    tapeActiveBtn.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF888888));
    tapeActiveBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFFFF6B00));
    tapeActiveBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF222222));
    tapePanel.addAndMakeVisible(tapeActiveBtn);
    tapeActiveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "tapeActive", tapeActiveBtn);

    // Componente visual de Tape Saturation (carretes)
    tapePanel.addAndMakeVisible(tapeSaturationComponent);

    // Perillas del Tape
    createKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, "tapeDrive", "TAPE DRIVE", " %");
    tapePanel.addAndMakeVisible(tapeDriveSlider);
    tapePanel.addAndMakeVisible(tapeDriveLabel);
    tapePanel.addAndMakeVisible(tapeDriveValue);

    createKnob(warmthSlider, warmthLabel, warmthValue, "warmth", "WARMTH / BIAS", " %");
    tapePanel.addAndMakeVisible(warmthSlider);
    tapePanel.addAndMakeVisible(warmthLabel);
    tapePanel.addAndMakeVisible(warmthValue);

    createKnob(dryWetSlider, dryWetLabel, dryWetValue, "dryWet", "DRY / WET", " %");
    tapePanel.addAndMakeVisible(dryWetSlider);
    tapePanel.addAndMakeVisible(dryWetLabel);
    tapePanel.addAndMakeVisible(dryWetValue);

    // Cambiar color de las perillas del Tape a naranja
    tapeDriveSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF6B00));
    warmthSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF6B00));
    dryWetSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF6B00));

    // ===== BUS COMPRESSOR: título, subtítulo, botón ACTIVE, medidor y perillas =====
    compSectionTitle.setText("SOLID BUS VCA COMPRESSOR", juce::NotificationType::dontSendNotification);
    compSectionTitle.setJustificationType(juce::Justification::centredLeft);
    compSectionTitle.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
    compSectionTitle.setColour(juce::Label::textColourId, juce::Colour(0xFF2EC4B6));
    compPanel.addAndMakeVisible(compSectionTitle);

    compSectionSubtitle.setText("Glue Dynamics & Punch Control", juce::NotificationType::dontSendNotification);
    compSectionSubtitle.setJustificationType(juce::Justification::centredLeft);
    compSectionSubtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    compSectionSubtitle.setColour(juce::Label::textColourId, juce::Colour(0xFF666666));
    compPanel.addAndMakeVisible(compSectionSubtitle);

    // Botón ACTIVE del Bus Compressor
    compActiveBtn.setButtonText("ACTIVE");
    compActiveBtn.setClickingTogglesState(true);
    compActiveBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF000000));
    compActiveBtn.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF888888));
    compActiveBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF2EC4B6));
    compActiveBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF222222));
    compPanel.addAndMakeVisible(compActiveBtn);
    compActiveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "compActive", compActiveBtn);

    // Medidor de Gain Reduction
    compPanel.addAndMakeVisible(busCompressorComponent);

    // Perillas del Compressor
    createKnob(thresholdSlider, thresholdLabel, thresholdValue, "threshold", "THRESHOLD", " dB");
    compPanel.addAndMakeVisible(thresholdSlider);
    compPanel.addAndMakeVisible(thresholdLabel);
    compPanel.addAndMakeVisible(thresholdValue);

    createKnob(ratioSlider, ratioLabel, ratioValue, "ratio", "RATIO", " :1");
    compPanel.addAndMakeVisible(ratioSlider);
    compPanel.addAndMakeVisible(ratioLabel);
    compPanel.addAndMakeVisible(ratioValue);

    createKnob(attackSlider, attackLabel, attackValue, "attack", "ATTACK", " ms");
    compPanel.addAndMakeVisible(attackSlider);
    compPanel.addAndMakeVisible(attackLabel);
    compPanel.addAndMakeVisible(attackValue);

    createKnob(releaseSlider, releaseLabel, releaseValue, "release", "RELEASE", " ms");
    compPanel.addAndMakeVisible(releaseSlider);
    compPanel.addAndMakeVisible(releaseLabel);
    compPanel.addAndMakeVisible(releaseValue);

    createKnob(makeupSlider, makeupLabel, makeupValue, "makeup", "MAKEUP GAIN", " dB");
    compPanel.addAndMakeVisible(makeupSlider);
    compPanel.addAndMakeVisible(makeupLabel);
    compPanel.addAndMakeVisible(makeupValue);

    // Cambiar color de las perillas del Compressor a teal
    thresholdSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    ratioSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    attackSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    releaseSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));
    makeupSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFF2EC4B6));

    // ===== NUEVO LIMITER: título, subtítulo, botón ACTIVE y medidor =====
    limiterSectionTitle.setText("TRUE PEAK LIMITER & LOUDNESS MAXIMIZER", juce::NotificationType::dontSendNotification);
    limiterSectionTitle.setJustificationType(juce::Justification::centredLeft);
    limiterSectionTitle.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
    limiterSectionTitle.setColour(juce::Label::textColourId, juce::Colour(0xFFFF007F)); // Rosa/Magenta
    limiterPanel.addAndMakeVisible(limiterSectionTitle);

    limiterSectionSubtitle.setText("Transparent Fast-Attack Ceiling Clamp", juce::NotificationType::dontSendNotification);
    limiterSectionSubtitle.setJustificationType(juce::Justification::centredLeft);
    limiterSectionSubtitle.setFont(juce::Font(juce::FontOptions(11.0f)));
    limiterSectionSubtitle.setColour(juce::Label::textColourId, juce::Colour(0xFF666666));
    limiterPanel.addAndMakeVisible(limiterSectionSubtitle);

    // Botón ACTIVE del Limiter
    limiterActiveBtn.setButtonText("ACTIVE");
    limiterActiveBtn.setClickingTogglesState(true);
    limiterActiveBtn.setColour(juce::TextButton::textColourOnId, juce::Colour(0xFF000000));
    limiterActiveBtn.setColour(juce::TextButton::textColourOffId, juce::Colour(0xFF888888));
    limiterActiveBtn.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFFFF007F)); // Rosa/Magenta
    limiterActiveBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xFF222222));
    limiterPanel.addAndMakeVisible(limiterActiveBtn);
    limiterActiveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment>(processorRef.parameters, "limiterActive", limiterActiveBtn);

    // Medidor de Gain Reduction
    limiterPanel.addAndMakeVisible(limiterComponent);

    // Limiter knobs
    createKnob(inputGainSlider, inputGainLabel, inputGainValue, "inputGain", "INPUT GAIN", " dB");
    limiterPanel.addAndMakeVisible(inputGainSlider);
    limiterPanel.addAndMakeVisible(inputGainLabel);
    limiterPanel.addAndMakeVisible(inputGainValue);

    createKnob(truePeakSlider, truePeakLabel, truePeakValue, "truePeak", "TRUE PEAK", " dB");
    limiterPanel.addAndMakeVisible(truePeakSlider);
    limiterPanel.addAndMakeVisible(truePeakLabel);
    limiterPanel.addAndMakeVisible(truePeakValue);

    // Cambiar color de las perillas del Limiter a rosa/magenta
    inputGainSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF007F));
    truePeakSlider.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xFFFF007F));

    addAndMakeVisible(spectrumAnalyzerComponent);
}

SynthRitualMasteringEditor::~SynthRitualMasteringEditor()
{
    // Función auxiliar para desconectar de forma segura
    auto removeUpdater = [](juce::Slider& slider, std::unique_ptr<SliderValueUpdater>& updater) {
        if (updater) {
            slider.removeListener(updater.get());
        }
    };

    // Desconectar TODOS los listeners ANTES de que se destruyan los updaters
    // EQ
    removeUpdater(lowGainSlider, valueUpdaters[0]);
    removeUpdater(lowFreqSlider, valueUpdaters[1]);
    removeUpdater(midGainSlider, valueUpdaters[2]);
    removeUpdater(midFreqSlider, valueUpdaters[3]);
    removeUpdater(highGainSlider, valueUpdaters[4]);
    removeUpdater(highFreqSlider, valueUpdaters[5]);
    removeUpdater(lowQSlider, valueUpdaters[6]);
    removeUpdater(midQSlider, valueUpdaters[7]);
    removeUpdater(highQSlider, valueUpdaters[8]);
    
    // Imager
    removeUpdater(lowWidthSlider, valueUpdaters[9]);
    removeUpdater(midWidthSlider, valueUpdaters[10]);
    removeUpdater(highWidthSlider, valueUpdaters[11]);
    
    // Tape
    removeUpdater(tapeDriveSlider, valueUpdaters[12]);
    removeUpdater(warmthSlider, valueUpdaters[13]);
    removeUpdater(dryWetSlider, valueUpdaters[14]);
    
    // Compressor
    removeUpdater(thresholdSlider, valueUpdaters[15]);
    removeUpdater(ratioSlider, valueUpdaters[16]);
    removeUpdater(attackSlider, valueUpdaters[17]);
    removeUpdater(releaseSlider, valueUpdaters[18]);
    removeUpdater(makeupSlider, valueUpdaters[19]);
    
    // Limiter
    removeUpdater(inputGainSlider, valueUpdaters[20]);
    removeUpdater(truePeakSlider, valueUpdaters[21]);

    // Limpiar los vectores
    valueUpdaters.clear();
    attachments.clear();

    // Quitar el LookAndFeel al final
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

    // ===== Spectrum y footer se reservan ANTES del tabbedComp =====
    auto spectrumArea = bounds.removeFromBottom(160);
    spectrumAnalyzerComponent.setBounds(spectrumArea);

    tabbedComp.setBounds(bounds);

    int contentW = tabbedComp.getWidth();
    int contentH = tabbedComp.getHeight() - 35;

    // ===== EQ =====
    eqSectionTitle.setBounds(20, 15, 360, 25);
    eqSectionSubtitle.setBounds(385, 17, juce::jmax(0, contentW - 520), 22);
    eqActiveBtn.setBounds(contentW - 110, 10, 90, 32);

    eqVisualizer.setBounds(20, 50, juce::jmax(0, contentW - 40), 200);

    int knobsTop = 256;
    int knobsH = juce::jmax(150, contentH - knobsTop - 10);
    eqKnobsPanel.setBounds(20, knobsTop, juce::jmax(0, contentW - 40), knobsH);

    int knobSize = 80;
    int spacing = 30;
    int valueBoxHeight = 22;

    auto positionKnob = [knobSize, valueBoxHeight](juce::Slider& slider, juce::Label& nameLabel, juce::Label& valueLabel,
                                                   int x, int y)
    {
        slider.setBounds(x, y, knobSize, knobSize);
        nameLabel.setBounds(x, y + knobSize + 5, knobSize, 15);
        valueLabel.setBounds(x + 10, y + knobSize + 22, knobSize - 20, valueBoxHeight);
    };

    int totalKnobBlockWidth = (6 * knobSize) + (5 * spacing);
    int panelWidth = eqKnobsPanel.getWidth();
    int eqStartX = (panelWidth - totalKnobBlockWidth) / 2;
    if (eqStartX < 10) eqStartX = 10;

    int eqStartY = 30;
    positionKnob(lowGainSlider, lowGainLabel, lowGainValue, eqStartX, eqStartY);
    positionKnob(lowFreqSlider, lowFreqLabel, lowFreqValue, eqStartX + (knobSize + spacing), eqStartY);
    positionKnob(midGainSlider, midGainLabel, midGainValue, eqStartX + (knobSize + spacing) * 2, eqStartY);
    positionKnob(midFreqSlider, midFreqLabel, midFreqValue, eqStartX + (knobSize + spacing) * 3, eqStartY);
    positionKnob(highGainSlider, highGainLabel, highGainValue, eqStartX + (knobSize + spacing) * 4, eqStartY);
    positionKnob(highFreqSlider, highFreqLabel, highFreqValue, eqStartX + (knobSize + spacing) * 5, eqStartY);

    // ===== NUEVO: Perillas de Q (segunda fila, más pequeñitas) =====
    int qKnobSize = 50;
    int qSpacing = 40;
    int qValueBoxHeight = 20;

    auto positionSmallKnob = [qKnobSize, qValueBoxHeight](juce::Slider& slider, juce::Label& nameLabel, juce::Label& valueLabel, int x, int y)
    {
        slider.setBounds(x, y, qKnobSize, qKnobSize);
        nameLabel.setBounds(x, y + qKnobSize + 3, qKnobSize, 14);
        valueLabel.setBounds(x + 5, y + qKnobSize + 18, qKnobSize - 10, qValueBoxHeight);
    };

    int totalQBlockWidth = (3 * qKnobSize) + (2 * qSpacing);
    int qStartX = (panelWidth - totalQBlockWidth) / 2;
    if (qStartX < 10) qStartX = 10;
    int qStartY = eqStartY + knobSize + 50;

    positionSmallKnob(lowQSlider, lowQLabel, lowQValue, qStartX, qStartY);
    positionSmallKnob(midQSlider, midQLabel, midQValue, qStartX + (qKnobSize + qSpacing), qStartY);
    positionSmallKnob(highQSlider, highQLabel, highQValue, qStartX + (qKnobSize + qSpacing) * 2, qStartY);

    // ===== IMAGER: título, subtítulo, perillas centradas debajo de cada tarjeta =====
    imagerSectionTitle.setBounds(20, 15, 360, 25);
    imagerSectionSubtitle.setBounds(385, 17, juce::jmax(0, contentW - 520), 22);

    int imgCompX = 20;
    int imgCompW = contentW - 40;
    int imgCardSpacing = 20;
    int imgCardWidth = (imgCompW - (imgCardSpacing * 4)) / 3;

    imagerActiveBtn.setBounds(contentW - 110, 10, 90, 32);
    stereoImagerComponent.setBounds(imgCompX, 50, juce::jmax(0, imgCompW), 200);

    int imgKnobY = 260;
    int imgCard0Center = imgCompX + imgCardSpacing + imgCardWidth / 2;
    int imgCard1Center = imgCompX + imgCardSpacing + (imgCardWidth + imgCardSpacing) + imgCardWidth / 2;
    int imgCard2Center = imgCompX + imgCardSpacing + (imgCardWidth + imgCardSpacing) * 2 + imgCardWidth / 2;

    positionKnob(lowWidthSlider, lowWidthLabel, lowWidthValue, imgCard0Center - knobSize / 2, imgKnobY);
    positionKnob(midWidthSlider, midWidthLabel, midWidthValue, imgCard1Center - knobSize / 2, imgKnobY);
    positionKnob(highWidthSlider, highWidthLabel, highWidthValue, imgCard2Center - knobSize / 2, imgKnobY);

    // ===== TAPE: perillas centradas debajo de cada carrete =====
    int tapeCompX = 20;
    int tapeCompW = contentW - 40;

    tapeSectionTitle.setBounds(20, 15, 360, 25);
    tapeSectionSubtitle.setBounds(385, 17, juce::jmax(0, contentW - 520), 22);
    tapeActiveBtn.setBounds(contentW - 110, 10, 90, 32);

    tapeSaturationComponent.setBounds(tapeCompX, 50, juce::jmax(0, tapeCompW), 180);

    int tapeKnobY = 245;
    int leftReelCenter = tapeCompX + tapeCompW / 4;
    int fluxCenter = tapeCompX + tapeCompW / 2;
    int rightReelCenter = tapeCompX + (3 * tapeCompW) / 4;

    positionKnob(tapeDriveSlider, tapeDriveLabel, tapeDriveValue, leftReelCenter - knobSize / 2, tapeKnobY);
    positionKnob(warmthSlider, warmthLabel, warmthValue, fluxCenter - knobSize / 2, tapeKnobY);
    positionKnob(dryWetSlider, dryWetLabel, dryWetValue, rightReelCenter - knobSize / 2, tapeKnobY);

    // ===== COMPRESSOR: título, subtítulo, botón ACTIVE, medidor y perillas =====
    compSectionTitle.setBounds(20, 15, 360, 25);
    compSectionSubtitle.setBounds(385, 17, juce::jmax(0, contentW - 520), 22);
    compActiveBtn.setBounds(contentW - 110, 10, 90, 32);

    // Medidor de Gain Reduction (debajo del título, antes de las perillas)
    busCompressorComponent.setBounds(20, 50, juce::jmax(0, contentW - 40), 120);

    // Perillas centradas debajo del medidor
    int compKnobY = 190;
    int totalCompKnobWidth = (5 * knobSize) + (4 * spacing);
    int compStartX = (contentW - 40 - totalCompKnobWidth) / 2 + 20;
    if (compStartX < 10) compStartX = 10;

    positionKnob(thresholdSlider, thresholdLabel, thresholdValue, compStartX, compKnobY);
    positionKnob(ratioSlider, ratioLabel, ratioValue, compStartX + (knobSize + spacing), compKnobY);
    positionKnob(attackSlider, attackLabel, attackValue, compStartX + (knobSize + spacing) * 2, compKnobY);
    positionKnob(releaseSlider, releaseLabel, releaseValue, compStartX + (knobSize + spacing) * 3, compKnobY);
    positionKnob(makeupSlider, makeupLabel, makeupValue, compStartX + (knobSize + spacing) * 4, compKnobY);

    // ===== NUEVO LIMITER: título, subtítulo, botón ACTIVE, medidor y perillas =====
    limiterSectionTitle.setBounds(20, 15, 360, 25);
    limiterSectionSubtitle.setBounds(385, 17, juce::jmax(0, contentW - 520), 22);
    limiterActiveBtn.setBounds(contentW - 110, 10, 90, 32);

    // Medidor de Gain Reduction (debajo del título, antes de las perillas)
    limiterComponent.setBounds(20, 50, juce::jmax(0, contentW - 40), 120);

    // Perillas centradas debajo del medidor (solo 2 perillas: Input Gain y True Peak)
    int limKnobY = 190;
    int totalLimKnobWidth = (2 * knobSize) + spacing;
    int limStartX = (contentW - 40 - totalLimKnobWidth) / 2 + 20;
    if (limStartX < 10) limStartX = 10;

    positionKnob(inputGainSlider, inputGainLabel, inputGainValue, limStartX, limKnobY);
    positionKnob(truePeakSlider, truePeakLabel, truePeakValue, limStartX + knobSize + spacing, limKnobY);
}
