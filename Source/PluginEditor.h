#pragma once

#include "PluginProcessor.h"
#include "CustomLookAndFeel.h"
#include <juce_gui_basics/juce_gui_basics.h>
#include "SpectrumAnalyzerComponent.h"
#include "StereoImagerComponent.h"
#include "TapeSaturationComponent.h"
#include "BusCompressorComponent.h"
#include "LimiterComponent.h"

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

// Visualizador con curva de respuesta suave + escala de frecuencias + letras A, B, C
class EQVisualizer : public juce::Component, public juce::Timer
{
public:
    EQVisualizer(juce::AudioProcessorValueTreeState& apvts) : parameters(apvts) { startTimerHz(30); }
    ~EQVisualizer() override { stopTimer(); }
    void timerCallback() override { repaint(); }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        if (bounds.getWidth() <= 0 || bounds.getHeight() <= 0) return;

        float freqAxisHeight = 20.0f;
        float graphArea = bounds.getHeight() - freqAxisHeight;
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
        auto gainToY = [&](float gain) -> float {
            float clampedGain = juce::jlimit(-24.0f, 24.0f, gain);
            return midY - (clampedGain / 24.0f) * ampScale;
        };

        auto getVal = [&](const juce::String& id, float def) -> float {
            auto* p = parameters.getRawParameterValue(id);
            return p ? p->load() : def;
        };

        float lowG = getVal("lowGain", 0.0f), lowF = getVal("lowFreq", 100.0f);
        float lowQ = getVal("lowQ", 0.7f);
        float midG = getVal("midGain", 0.0f), midF = getVal("midFreq", 1152.0f);
        float midQ = getVal("midQ", 1.0f);
        float highG = getVal("highGain", 0.0f), highF = getVal("highFreq", 7044.0f);
        float highQ = getVal("highQ", 0.7f);

        g.setColour(juce::Colour(0xFF333333));
        g.drawLine(leftPad, midY, bounds.getWidth() - rightPad, midY, 1.0f);

        auto bell = [](float freq, float center, float gain, float q) -> float {
            if (gain == 0.0f) return 0.0f;
            float ratio = std::log2(freq / center);
            float qFactor = q * 1.5f;
            return gain * std::exp(-(ratio * ratio) * qFactor);
        };

        juce::Path curve;
        for (int i = 0; i <= 240; ++i)
        {
            float x = leftPad + (usableW * i / 240.0f);
            float f = xToFreq(x);
            float total = bell(f, lowF, lowG, lowQ) + bell(f, midF, midG, midQ) + bell(f, highF, highG, highQ);
            float y = gainToY(total);
            if (i == 0) curve.startNewSubPath(x, y);
            else curve.lineTo(x, y);
        }
        g.setColour(juce::Colour(0xFF00D4FF));
        g.strokePath(curve, juce::PathStrokeType(2.5f, juce::PathStrokeType::curved, juce::PathStrokeType::rounded));

        const float dashes[] = { 2.0f, 2.0f };
        auto drawNode = [&](float f, float gain, const juce::String& label) {
            float x = freqToX(f);
            float y = gainToY(gain);

            g.setColour(juce::Colour(0xFF444444));
            g.drawDashedLine(juce::Line<float>(x, 14.0f, x, graphArea - 14.0f), dashes, 2, 1.0f);

            g.setColour(juce::Colour(0xFF00D4FF));
            g.fillEllipse(x - 6.0f, y - 6.0f, 12.0f, 12.0f);
            g.setColour(juce::Colour(0xFFFFFFFF));
            g.drawEllipse(x - 6.0f, y - 6.0f, 12.0f, 12.0f, 1.5f);

            g.setColour(juce::Colour(0xFF00D4FF));
            g.setFont(juce::Font(juce::FontOptions(14.0f, juce::Font::bold)));
            g.drawText(label, juce::Rectangle<float>(x + 12.0f, y - 12.0f, 20.0f, 24.0f), juce::Justification::centredLeft);
        };

        drawNode(lowF, lowG, "A");
        drawNode(midF, midG, "B");
        drawNode(highF, highG, "C");

        float freqMarkers[] = { 20, 50, 100, 200, 500, 1000, 2000, 5000, 10000, 20000 };
        juce::String freqLabels[] = { "20", "50", "100", "200", "500", "1k", "2k", "5k", "10k", "20k" };
        g.setFont(juce::Font(juce::FontOptions(9.0f)));
        for (int i = 0; i < 10; ++i)
        {
            float x = freqToX(freqMarkers[i]);
            g.setColour(juce::Colour(0xFF2a2a2a));
            g.drawLine(x, graphArea - 5.0f, x, graphArea, 1.0f);
            g.setColour(juce::Colour(0xFF666666));
            g.drawText(freqLabels[i], juce::Rectangle<float>(x - 12.0f, graphArea + 2.0f, 24.0f, freqAxisHeight - 2.0f), juce::Justification::centred);
        }
    }

    void mouseDown(const juce::MouseEvent& e) override
    {
        float mx = (float)e.x, my = (float)e.y;
        float boundsH = (float)getHeight() - 20.0f;
        float midY = boundsH * 0.5f;
        float ampScale = boundsH * 0.4f;

        auto getVal = [&](const juce::String& id, float def) -> float {
            auto* p = parameters.getRawParameterValue(id);
            return p ? p->load() : def;
        };
        auto freqToX = [&](float f) -> float {
            float leftPad = 20.0f, rightPad = 20.0f;
            float usableW = (float)getWidth() - leftPad - rightPad;
            float minLog = std::log10(20.0f), maxLog = std::log10(20000.0f);
            float t = (std::log10(juce::jlimit(20.0f, 20000.0f, f)) - minLog) / (maxLog - minLog);
            return leftPad + t * usableW;
        };
        auto gainToY = [&](float gain) -> float {
            float clampedGain = juce::jlimit(-24.0f, 24.0f, gain);
            return midY - (clampedGain / 24.0f) * ampScale;
        };

        float lowF = getVal("lowFreq", 100.0f), lowG = getVal("lowGain", 0.0f);
        float midF = getVal("midFreq", 1152.0f), midG = getVal("midGain", 0.0f);
        float highF = getVal("highFreq", 7044.0f), highG = getVal("highGain", 0.0f);

        auto dist = [](float x1, float y1, float x2, float y2) { return std::sqrt(std::pow(x1-x2,2) + std::pow(y1-y2,2)); };

        if (dist(mx, my, freqToX(lowF), gainToY(lowG)) < 15.0f) draggedNode = 0;
        else if (dist(mx, my, freqToX(midF), gainToY(midG)) < 15.0f) draggedNode = 1;
        else if (dist(mx, my, freqToX(highF), gainToY(highG)) < 15.0f) draggedNode = 2;
    }

    void mouseDrag(const juce::MouseEvent& e) override
    {
        if (draggedNode == -1) return;

        float mx = (float)e.x, my = (float)e.y;
        float boundsH = (float)getHeight() - 20.0f;
        float midY = boundsH * 0.5f;
        float ampScale = boundsH * 0.4f;
        float leftPad = 20.0f, rightPad = 20.0f;
        float usableW = (float)getWidth() - leftPad - rightPad;
        float minLog = std::log10(20.0f), maxLog = std::log10(20000.0f);

        float t = (mx - leftPad) / usableW;
        float newFreq = std::pow(10.0f, minLog + t * (maxLog - minLog));
        float newGain = (midY - my) / ampScale * 24.0f;

        newFreq = juce::jlimit(20.0f, 20000.0f, newFreq);
        newGain = juce::jlimit(-24.0f, 24.0f, newGain);

        juce::String freqID = (draggedNode == 0) ? "lowFreq" : (draggedNode == 1) ? "midFreq" : "highFreq";
        juce::String gainID = (draggedNode == 0) ? "lowGain" : (draggedNode == 1) ? "midGain" : "highGain";

        auto updateParam = [&](const juce::String& id, float val) {
            auto* param = parameters.getParameter(id);
            if (param)
            {
                param->beginChangeGesture();
                param->setValueNotifyingHost(param->convertTo0to1(val));
                param->endChangeGesture();
            }
        };

        updateParam(freqID, newFreq);
        updateParam(gainID, newGain);
    }

    void mouseUp(const juce::MouseEvent& e) override
    {
        (void)e;
        draggedNode = -1;
    }

private:
    juce::AudioProcessorValueTreeState& parameters;
    int draggedNode = -1;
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
    // ============================================================
    // ORDEN DE DESTRUCCIÓN SEGURO (C++ destruye en orden INVERSO)
    // ============================================================
    // 1. Referencia (no se destruye)
    SynthRitualMasteringProcessor& processorRef;

    // 2. LookAndFeel (se destruye el ÚLTIMO, todos los hijos lo usan)
    CustomLookAndFeel customLookAndFeel;

    // 3. Componentes custom (dependen de processorRef)
    SpectrumAnalyzerComponent spectrumAnalyzerComponent;
    TapeSaturationComponent tapeSaturationComponent;
    BusCompressorComponent busCompressorComponent;
    LimiterComponent limiterComponent;

    // 4. Timers (se destruyen antes que los paneles que los contienen)
    LevelMeter levelMeter;
    EQVisualizer eqVisualizer;

    // 5. Paneles contenedores (se destruyen DESPUÉS que tabbedComp)
    DarkPanel eqPanel, imagerPanel, tapePanel, compPanel, limiterPanel;
    RoundedPanel eqKnobsPanel;

    // 6. TabbedComponent (se destruye ANTES que los paneles que contiene)
    juce::TabbedComponent tabbedComp;

    // 7. Labels de sección
    juce::Label headerLabel;
    juce::Label eqSectionTitle;
    juce::Label eqSectionSubtitle;
    juce::Label imagerSectionTitle;
    juce::Label imagerSectionSubtitle;
    juce::Label tapeSectionTitle;
    juce::Label tapeSectionSubtitle;
    juce::Label compSectionTitle;
    juce::Label compSectionSubtitle;
    juce::Label limiterSectionTitle;
    juce::Label limiterSectionSubtitle;

    // 8. Sliders y Labels de la EQ
    juce::Slider lowGainSlider, lowFreqSlider, midGainSlider, midFreqSlider, highGainSlider, highFreqSlider;
    juce::Label lowGainLabel, lowFreqLabel, midGainLabel, midFreqLabel, highGainLabel, highFreqLabel;
    juce::Label lowGainValue, lowFreqValue, midGainValue, midFreqValue, highGainValue, highFreqValue;

    // 9. Sliders y Labels de Q
    juce::Slider lowQSlider, midQSlider, highQSlider;
    juce::Label lowQLabel, midQLabel, highQLabel;
    juce::Label lowQValue, midQValue, highQValue;

    // 10. Sliders y Labels del Imager
    juce::Slider lowWidthSlider, midWidthSlider, highWidthSlider;
    juce::Label lowWidthLabel, midWidthLabel, highWidthLabel;
    juce::Label lowWidthValue, midWidthValue, highWidthValue;

    // ⚠️ StereoImagerComponent MOVIDO AQUÍ (después de los sliders del imager)
    // Se destruye ANTES que los sliders, así puede llamar a removeListener con seguridad
    StereoImagerComponent stereoImagerComponent;

    // 11. Sliders y Labels del Tape
    juce::Slider tapeDriveSlider, warmthSlider, dryWetSlider;
    juce::Label tapeDriveLabel, warmthLabel, dryWetLabel;
    juce::Label tapeDriveValue, warmthValue, dryWetValue;

    // 12. Sliders y Labels del Compressor
    juce::Slider thresholdSlider, ratioSlider, attackSlider, releaseSlider, makeupSlider;
    juce::Label thresholdLabel, ratioLabel, attackLabel, releaseLabel, makeupLabel;
    juce::Label thresholdValue, ratioValue, attackValue, releaseValue, makeupValue;

    // 13. Sliders y Labels del Limiter
    juce::Slider inputGainSlider, truePeakSlider;
    juce::Label inputGainLabel, truePeakLabel;
    juce::Label inputGainValue, truePeakValue;

    // 14. Botones (se destruyen antes que sus attachments)
    juce::TextButton activeButton;
    juce::TextButton eqActiveBtn;
    juce::TextButton imagerActiveBtn;
    juce::TextButton tapeActiveBtn;
    juce::TextButton compActiveBtn;
    juce::TextButton limiterActiveBtn;

    // 15. Attachments individuales (se destruyen antes que los vectores)
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> activeAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> eqActiveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> imagerActiveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> tapeActiveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> compActiveAttachment;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ButtonAttachment> limiterActiveAttachment;

    // 16. Vectores (se destruyen los PRIMERO de todo)
    std::vector<std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>> attachments;
    std::vector<std::unique_ptr<SliderValueUpdater>> valueUpdaters;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SynthRitualMasteringEditor)
};
