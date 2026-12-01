#include "PluginProcessor.h"
#include "PluginEditor.h"

SynthRitualMasteringEditor::SynthRitualMasteringEditor (SynthRitualMasteringProcessor& p)
    : AudioProcessorEditor (&p), processorRef (p)
{
    // Asignar nuestro LookAndFeel personalizado a todo el editor
    setLookAndFeel(&customLookAndFeel);

    setSize (800, 500);
    setResizable (true, true);

    // Configurar el botón ACTIVE
    activeButton.setButtonText("ACTIVE");
    activeButton.setToggleState(true, juce::NotificationType::dontSendNotification);
    addAndMakeVisible(activeButton);

    // Configurar etiquetas
    headerLabel.setText("SYNTH RITUAL • MASTERING SUITE", juce::NotificationType::dontSendNotification);
    headerLabel.setJustificationType(juce::Justification::centred);
    headerLabel.setFont(juce::Font(20.0f, juce::Font::bold));
    headerLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
    addAndMakeVisible(headerLabel);

    subHeaderLabel.setText("ANALOG / DIGITAL HYBRID", juce::NotificationType::dontSendNotification);
    subHeaderLabel.setJustificationType(juce::Justification::centred);
    subHeaderLabel.setFont(juce::Font(12.0f));
    subHeaderLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF888888));
    addAndMakeVisible(subHeaderLabel);
}

SynthRitualMasteringEditor::~SynthRitualMasteringEditor()
{
    setLookAndFeel(nullptr); // Limpieza de memoria
}

void SynthRitualMasteringEditor::paint (juce::Graphics& g)
{
    // Fondo principal oscuro
    g.fillAll(juce::Colour(0xFF121212));

    // Panel superior (cabecera)
    auto headerArea = getLocalBounds().removeFromTop(60);
    g.setColour(juce::Colour(0xFF1E1E1E));
    g.fillRect(headerArea);

    // Línea separadora sutil
    g.setColour(juce::Colour(0xFF333333));
    g.drawHorizontalLine(headerArea.getBottom(), 0.0f, (float)getWidth());

    // Footer
    auto footerArea = getLocalBounds().removeFromBottom(30);
    g.setColour(juce::Colour(0xFF1E1E1E));
    g.fillRect(footerArea);
    g.setColour(juce::Colour(0xFF888888));
    g.setFont(10.0f);
    g.drawText("DSP Engine 64-bit / Ready", footerArea.removeFromLeft(200), juce::Justification::centredLeft);
    g.drawText("SYNTH RITUAL • VST3 / AU Mastering Chain", footerArea, juce::Justification::centredRight);
}

void SynthRitualMasteringEditor::resized()
{
    auto bounds = getLocalBounds();

    // Cabecera
    auto headerArea = bounds.removeFromTop(60);
    headerLabel.setBounds(headerArea.removeFromTop(35));
    subHeaderLabel.setBounds(headerArea);
    activeButton.setBounds(headerArea.removeFromRight(100).reduced(10));

    // Aquí añadiremos las pestañas y perillas en el siguiente paso
}
