#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>

// ============================================================================
// CLASES AUXILIARES
// ============================================================================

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
    LevelMeter(SynthRitualMasteringProcessor& p) : proc(p) { startTimerHz(30); }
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
    void paint(juce::Graphics& g) override { g.fillAll(juce::Colour(0xFF0a0a0a)); }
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

// ============================================================================
// VISUALIZADOR DE CURVA DE EQ (Con escala de frecuencias y rango ±24dB)
// ============================================================================
class EQVisualizer : public juce::Component, public juce::Timer
{
public:
    EQVisualizer(juce::AudioProcessorValueTreeState& apvts) : parameters(apvts) { startTimerHz(30); }
    ~EQVisualizer() override { stopTimer(); }
    void timerCallback() override { repaint(); }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0)
            return;

        float freqAxisHeight = 20.0f;
        float graphArea = bounds.getHeight() - freqAxisHeight;
        juce::Rectangle<float> graphBounds(bounds.getX(), bounds.getY(), bounds.getWidth(), graphArea);

        g.setColour(juce::Colour(0xFF111111));
        g.fillRoundedRectangle(bounds, 10.0f);
        g.setColour(juce::Colour(0xFF222222));
        g.drawRoundedRectangle(bounds.reduced(0.5f), 10.0f, 1.0f);

        float midY = graphArea * 0.5f;
        float leftPad = 20.0f, rightPad = 20.0f;
        float usableW = bounds.getWidth() - leftPad - rightPad;
        float minLog = std::log10(20.0f), maxLog = std::log10(20000.0f);
        float ampScale = graphArea * 0.4f;

        auto xToFreq = [&](float x) -> float {
            float t = (x - leftPad) / usableW;
            return std::pow(10.0f, minLog + t * (maxLog - minLog));
        };
        auto freqToX = [&](float f) -> float {
            float t = (std::log10(juce::jlimit(20.0f, 20000.0f, f)) - minLog) / (maxLog - minLog);
            return leftPad + t * usableW;
        };

        auto* pLowG  = parameters.getRawParameterValue("lowGain");
        auto* pLowF  = parameters.getRawParameterValue("lowFreq");
        auto* pMidG  = parameters.getRawParameterValue("midGain");
        auto* pMidF  = parameters.getRawParameterValue("midFreq");
        auto* pHighG = parameters.getRawParameterValue("highGain");
        auto* pHighF = parameters.getRawParameterValue("highFreq");

        float lowG  = pLowG  ? pLowG->load()  : 0.0f;
        float lowF  = pLowF  ? pLowF->load()  : 100.0f;
        float midG  = pMidG  ? pMidG->load()  : 0.0f;
        float midF  = pMidF  ? pMidF->load()  : 1152.0f;
        float highG = pHighG ? pHighG->load() : 0.0f;
        float highF = pHighF ? pHighF->load() : 7044.0f;

        auto bell = [](float freq, float center, float gain) -> float {
            float ratio = std::log2(freq / center);
            return gain * std::exp(-(ratio * ratio) / 2.0f);
        };

        // Línea de referencia 0 dB
        g.setColour(juce::Colour(0xFF333333));
        g.drawLine(leftPad, midY, bounds.getWidth() - rightPad, midY, 1.0f);

        // Curva suave (CORREGIDO: /24.0f para que no se salga de la pantalla)
        juce::Path curve;
        int steps = 240;
        for (int i = 0; i <= steps; ++i)
        {
            float x = leftPad + (usableW * i / steps);
            float f = xToFreq(x);
            float total = bell(f, lowF, lowG) + bell(f, midF, midG) + bell(f, highF, highG);
            float y = midY - (total / 24.0f) * ampScale;
            if (i == 0) curve.startNewSubPath(x, y);
            else curve.lineTo(x, y);
        }
        g.setColour(juce::Colour(0xFF00D4FF));
        g.strokePath(curve, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        // Puntos de corte + líneas punteadas (CORREGIDO: /24.0f)
        const float dashes[] = { 2.0f, 2.0f };
        auto drawNode = [&](float f, float gain) {
            float x = freqToX(f);
            float y = midY - (gain / 24.0f) * ampScale;
            g.setColour(juce::Colour(0xFF444444));
            g.drawDashedLine(juce::Line<float>(x, 14.0f, x, graphArea - 14.0f), dashes, 2, 1.0f);
            g.setColour(juce::Colour(0xFF00D4FF));
            g.fillEllipse(x - 5.0f, y - 5.0f, 10.0f, 10.0f);
            g.setColour(juce::Colour(0xFFFFFFFF));
            g.drawEllipse(x - 5.0f, y - 5.0f, 10.0f, 10.0f, 1.0f);
        };
        drawNode(lowF, lowG);
        drawNode(midF, midG);
        drawNode(highF, highG);

        // Escala de frecuencias en eje X
        float freqMarkers[] = { 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000 };
        juce::String freqLabels[] = { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };
        
        g.setFont(juce::Font(juce::FontOptions(9.0f)));
        g.setColour(juce::Colour(0xFF555555));
        
        for (int i = 0; i < 10; ++i)
        {
            float x = freqToX(freqMarkers[i]);
            g.setColour(juce::Colour(0xFF2a2a2a));
            g.drawLine(x, graphArea - 5.0f, x, graphArea, 1.0f);
            g.setColour(juce::Colour(0xFF666666));
            g.drawText(freqLabels[i], 
                      juce::Rectangle<float>(x - 12.0f, graphArea + 2.0f, 24.0f, freqAxisHeight - 2.0f),
                      juce::Justification::centred);
        }
    }

private:
    juce::AudioProcessorValueTreeState& parameters;
};

// ============================================================================
// EDITOR PRINCIPAL
// ============================================================================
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