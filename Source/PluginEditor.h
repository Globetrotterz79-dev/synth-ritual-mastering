#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>

// Helper class para actualizar labels cuando cambia el slider
class SliderValueUpdater : public juce::Slider::Listener
{
public:
    SliderValueUpdater(juce::Label& label, const juce::String& suffix)
        : valueLabel(label), valueSuffix(suffix) {}

    void sliderValueChanged(juce::Slider* slider) override
    {
        valueLabel.setText(slider->getTextFromValue(slider->getValue()) + valueSuffix,
                          juce::NotificationType::dontSendNotification);
    }

private:
    juce::Label& valueLabel;
    juce::String valueSuffix;
};

class LevelMeter : public juce::Component, public juce::Timer
{
public:
    LevelMeter(SynthRitualMasteringProcessor& p) : proc(p) 
    { 
        startTimerHz(30);
    }
    
    ~LevelMeter() override { stopTimer(); }
    void timerCallback() override { repaint(); }
    
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        float levelL = proc.outputLevelLeft.load();
        float levelR = proc.outputLevelRight.load();
        
        float widthL = juce::jlimit(0.0f, 1.0f, juce::jmap(levelL, -60.0f, 0.0f, 0.0f, 1.0f));
        float widthR = juce::jlimit(0.0f, 1.0f, juce::jmap(levelR, -60.0f, 0.0f, 0.0f, 1.0f));
        
        g.setColour(juce::Colour(0xFF111111));
        g.fillRect(bounds);
        
        g.setColour(juce::Colour(0xFF00D4FF));
        g.fillRect(0.0f, 0.0f, bounds.getWidth() * widthL, bounds.getHeight() / 2.0f);
        
        g.setColour(juce::Colour(0xFFFF006E));
        g.fillRect(0.0f, bounds.getHeight() / 2.0f, bounds.getWidth() * widthR, bounds.getHeight() / 2.0f);
    }

private:
    SynthRitualMasteringProcessor& proc;
};

class DarkPanel : public juce::Component
{
public:
    void paint(juce::Graphics& g) override
    {
        g.fillAll(juce::Colour(0xFF0a0a0a));
    }
};

// Panel con bordes redondeados para agrupar controles
class RoundedPanel : public juce::Component
{
public:
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        g.setColour(juce::Colour(0xFF1a1a1a));
        g.fillRoundedRectangle(bounds, 12.0f);
    }
};

// NUEVO: Visualizador de la curva de EQ (línea + 3 puntos de corte)
class EQVisualizer : public juce::Component, public juce::Timer
{
public:
    EQVisualizer(juce::AudioProcessorValueTreeState& apvts) : parameters(apvts)
    {
        startTimerHz(30);
    }
    
    ~EQVisualizer() override { stopTimer(); }
    void timerCallback() override { repaint(); }
    
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0)
            return;
        
        // Panel redondeado de fondo
        g.setColour(juce::Colour(0xFF111111));
        g.fillRoundedRectangle(bounds, 10.0f);
        g.setColour(juce::Colour(0xFF222222));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 10.0f, 1.0f);
        
        // Línea horizontal central (la "línea de cero")
        float midY = bounds.getHeight() * 0.5f;
        g.setColour(juce::Colour(0xFF00D4FF));
        g.drawLine(12.0f, midY, bounds.getWidth() - 12.0f, midY, 2.0f);
        
        // Convertir frecuencia a posición X (escala logarítmica 20Hz - 20kHz)
        auto freqToX = [bounds](float freq) -> float
        {
            float minLog = std::log10(20.0f);
            float maxLog = std::log10(20000.0f);
            float freqLog = std::log10(juce::jlimit(20.0f, 20000.0f, freq));
            float normalized = (freqLog - minLog) / (maxLog - minLog);
            return 20.0f + normalized * (bounds.getWidth() - 40.0f);
        };
        
        // Leer frecuencias actuales (seguro: verificación nullptr)
        auto* lowP  = parameters.getRawParameterValue("lowFreq");
        auto* midP  = parameters.getRawParameterValue("midFreq");
        auto* highP = parameters.getRawParameterValue("highFreq");
        
        float lowFreq  = lowP  ? lowP->load()  : 100.0f;
        float midFreq  = midP  ? midP->load()  : 1152.0f;
        float highFreq = highP ? highP->load() : 7044.0f;
        
        const float dashes[] = { 2.0f, 2.0f };
        
        auto drawPoint = [&g, &bounds, midY, &dashes](float x)
        {
            // Línea punteada vertical
            g.setColour(juce::Colour(0xFF444444));
            g.drawDashedLine(juce::Line<float>(x, 14.0f, x, bounds.getHeight() - 14.0f),
                             dashes, 2, 1.0f);
            // Punto azul con borde blanco
            g.setColour(juce::Colour(0xFF00D4FF));
            g.fillEllipse(x - 5.0f, midY - 5.0f, 10.0f, 10.0f);
            g.setColour(juce::Colour(0xFFFFFFFF));
            g.drawEllipse(x - 5.0f, midY - 5.0f, 10.0f, 10.0f, 1.0f);
        };
        
        drawPoint(freqToX(lowFreq));
        drawPoint(freqToX(midFreq));
        drawPoint(freqToX(highFreq));
    }

private:
    juce::AudioProcessorValueTreeState& parameters;
};

class SynthRitualMasteringEditor : public juce::AudioProcessorEditor
{
public:
    SynthRitualMasteringEditor (SynthRitualMasteringProcessor&);
    ~SynthRitualMasteringEditor() override;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    SynthRitualMasteringProcessor& processorRef;
    CustomLookAndFeel customLookAndFeel;

    juce::TabbedComponent tabbedComp;
    DarkPanel eqPanel, imagerPanel, tapePanel, compPanel, limiterPanel;
    
    // Título y subtítulo de la sección EQ
    juce::Label eqSectionTitle;
    juce::Label eqSectionSubtitle;
    RoundedPanel eqKnobsPanel;
    EQVisualizer eqVisualizer;   // NUEVO
    
    juce::Label headerLabel;
    juce::TextButton activeButton;
    LevelMeter levelMeter;

    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> activeAttachment;

    // EQ
    juce::Slider lowGainSlider, lowFreqSlider, midGainSlider, midFreqSlider, highGainSlider, highFreqSlider;
    juce::Label lowGainLabel, lowFreqLabel, midGainLabel, midFreqLabel, highGainLabel, highFreqLabel;
    juce::Label lowGainValue, lowFreqValue, midGainValue, midFreqValue, highGainValue, highFreqValue;

    // Imager
    juce::Slider lowWidthSlider, midWidthSlider, highWidthSlider;
    juce::Label lowWidthLabel, midWidthLabel, highWidthLabel;
    juce::Label lowWidthValue, midWidthValue, highWidthValue;

    // Tape
    juce::Slider tapeDriveSlider, warmthSlider, dryWetSlider;
    juce::Label tapeDriveLabel, warmthLabel, dryWetLabel;
    juce::Label tapeDriveValue, warmthValue, dryWetValue;

    // Compressor
    juce::Slider thresholdSlider, ratioSlider, attackSlider, releaseSlider, makeupSlider;
    juce::Label thresholdLabel, ratioLabel, attackLabel, releaseLabel, makeupLabel;
    juce::Label thresholdValue, ratioValue, attackValue, releaseValue, makeupValue;

    // Limiter
    juce::Slider inputGainSlider, truePeakSlider;
    juce::Label inputGainLabel, truePeakLabel;
    juce::Label inputGainValue, truePeakValue;
    
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
    std::vector<std::unique_ptr<SliderValueUpdater>> valueUpdaters;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};