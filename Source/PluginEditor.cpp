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

    // SLIDERS NATIVOS DE JUCE (sin clase Knob)
    lowGainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    lowGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(lowGainSlider);
    lowGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, "lowGain", lowGainSlider);

    lowFreqSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    lowFreqSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(lowFreqSlider);
    lowFreqAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, "lowFreq", lowFreqSlider);

    midGainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    midGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(midGainSlider);
    midGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, "midGain", midGainSlider);

    midFreqSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    midFreqSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(midFreqSlider);
    midFreqAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, "midFreq", midFreqSlider);

    highGainSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    highGainSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(highGainSlider);
    highGainAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, "highGain", highGainSlider);

    highFreqSlider.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    highFreqSlider.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 20);
    addAndMakeVisible(highFreqSlider);
    highFreqAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processorRef.parameters, "highFreq", highFreqSlider);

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

    // POSICIONAR LOS 6 SLIDERS NATIVOS (2 filas x 3 columnas)
    int sliderSize = 100;
    int spacing = 30;
    int startX = 50;
    int startY = 80;

    lowGainSlider.setBounds(startX, startY, sliderSize, sliderSize + 20);
    lowFreqSlider.setBounds(startX + sliderSize + spacing, startY, sliderSize, sliderSize + 20);
    midGainSlider.setBounds(startX + (sliderSize + spacing) * 2, startY, sliderSize, sliderSize + 20);
    midFreqSlider.setBounds(startX, startY + sliderSize + 30, sliderSize, sliderSize + 20);
    highGainSlider.setBounds(startX + sliderSize + spacing, startY + sliderSize + 30, sliderSize, sliderSize + 20);
    highFreqSlider.setBounds(startX + (sliderSize + spacing) * 2, startY + sliderSize + 30, sliderSize, sliderSize + 20);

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