#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>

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

// Visualizador de curva de EQ con respuesta en frecuencia real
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
        
        // Fondo del panel
        g.setColour(juce::Colour(0xFF111111));
        g.fillRoundedRectangle(bounds, 10.0f);
        g.setColour(juce::Colour(0xFF222222));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 10.0f, 1.0f);
        
        // Línea central (0 dB)
        float midY = bounds.getHeight() * 0.5f;
        
        // Convertir frecuencia a posición X (escala logarítmica)
        auto freqToX = [bounds](float freq) -> float
        {
            float minLog = std::log10(20.0f);
            float maxLog = std::log10(20000.0f);
            float freqLog = std::log10(juce::jlimit(20.0f, 20000.0f, freq));
            float normalized = (freqLog - minLog) / (maxLog - minLog);
            return 20.0f + normalized * (bounds.getWidth() - 40.0f);
        };
        
        // Convertir ganancia dB a posición Y
        auto gainToY = [bounds, midY](float gainDB) -> float
        {
            float maxGain = 12.0f;
            float normalized = gainDB / maxGain;
            return midY - (normalized * (bounds.getHeight() * 0.4f));
        };
        
        // Leer parámetros
        auto* lowGainP = parameters.getRawParameterValue("lowGain");
        auto* lowFreqP = parameters.getRawParameterValue("lowFreq");
        auto* midGainP = parameters.getRawParameterValue("midGain");
        auto* midFreqP = parameters.getRawParameterValue("midFreq");
        auto* highGainP = parameters.getRawParameterValue("highGain");
        auto* highFreqP = parameters.getRawParameterValue("highFreq");
        
        float lowGain = lowGainP ? lowGainP->load() : 0.0f;
        float lowFreq = lowFreqP ? lowFreqP->load() : 100.0f;
        float midGain = midGainP ? midGainP->load() : 0.0f;
        float midFreq = midFreqP ? midFreqP->load() : 1152.0f;
        float highGain = highGainP ? highGainP->load() : 0.0f;
        float highFreq = highFreqP ? highFreqP->load() : 7044.0f;
        
        // Dibujar la curva de respuesta en frecuencia
        juce::Path curve;
        float startX = 20.0f;
        float startY = midY;
        curve.startNewSubPath(startX, startY);
        
        // Punto 1: LOW FREQ con LOW GAIN
        float x1 = freqToX(lowFreq);
        float y1 = gainToY(lowGain);
        curve.lineTo(x1, y1);
        
        // Punto 2: MID FREQ con MID GAIN
        float x2 = freqToX(midFreq);
        float y2 = gainToY(midGain);
        curve.lineTo(x2, y2);
        
        // Punto 3: HIGH FREQ con HIGH GAIN
        float x3 = freqToX(highFreq);
        float y3 = gainToY(highGain);
        curve.lineTo(x3, y3);
        
        // Volver a la línea base
        curve.lineTo(bounds.getWidth() - 20.0f, midY);
        
        g.setColour(juce::Colour(0xFF00D4FF));
        g.strokePath(curve, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));
        
        // Dibujar puntos en las frecuencias de corte
        const float dashes[] = { 2.0f, 2.0f };
        
        auto drawPoint = [&g, &dashes](float x, float y)
        {
            // Línea punteada vertical
            g.setColour(juce::Colour(0xFF444444));
            g.drawDashedLine(juce::Line<float>(x, 14.0f, x, 186.0f), dashes, 2, 1.0f);
            
            // Punto azul
            g.setColour(juce::Colour(0xFF00D4FF));
            g.fillEllipse(x - 5.0f, y - 5.0f, 10.0f, 10.0f);
            g.setColour(juce::Colour(0xFFFFFFFF));
            g.drawEllipse(x - 5.0f, y - 5.0f, 10.0f, 10.0f, 1.0f);
        };
        
        drawPoint(x1, y1);
        drawPoint(x2, y2);
        drawPoint(x3, y3);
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
    
    juce::Label eqSectionTitle;
    juce::Label eqSectionSubtitle;
    RoundedPanel eqVisualizerPanel;
    RoundedPanel eqKnobsPanel;
    EQVisualizer eqVisualizer;
    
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