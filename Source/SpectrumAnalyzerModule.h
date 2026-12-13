#pragma once

#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_dsp/juce_dsp.h>
#include <algorithm>
#include <atomic>
#include <cmath>
#include <vector>

class SpectrumAnalyzerModule
{
public:
    static constexpr int fftOrder = 12;
    static constexpr int fftSize  = 1 << fftOrder;
    static constexpr int numBins  = fftSize / 2;
    static constexpr int fifoCapacity = fftSize * 4;

    SpectrumAnalyzerModule()
        : fft(fftOrder),
          abstractFifo(fifoCapacity),
          fifoL(fifoCapacity, 0.0f),
          fifoR(fifoCapacity, 0.0f),
          historyL(fftSize, 0.0f),
          historyR(fftSize, 0.0f),
          hannWindow(fftSize, 0.0f),
          fftDataL(fftSize * 2, 0.0f),
          fftDataR(fftSize * 2, 0.0f),
          spectrumData(numBins, 0.0f)
    {
        for (int i = 0; i < fftSize; ++i)
        {
            hannWindow[i] = 0.5f * (1.0f - std::cos(juce::MathConstants<float>::twoPi
                                                    * static_cast<float>(i)
                                                    / static_cast<float>(fftSize - 1)));
        }
    }

    void prepare(double sr, int samplesPerBlock)
    {
        juce::ignoreUnused(samplesPerBlock);
        sampleRate.store(sr > 0.0 ? sr : 44100.0, std::memory_order_relaxed);
        pendingReset.store(true, std::memory_order_release);
    }

    void process(const juce::AudioBuffer<float>& buffer)
    {
        const int numSamples = buffer.getNumSamples();
        const int numChannels = buffer.getNumChannels();
        if (numSamples <= 0 || numChannels <= 0)
            return;

        const float* left = buffer.getReadPointer(0);
        const float* right = (numChannels > 1) ? buffer.getReadPointer(1) : left;

        const int freeSpace = abstractFifo.getFreeSpace();
        const int toWrite = juce::jmin(numSamples, freeSpace);
        if (toWrite <= 0)
            return;

        const int srcOffset = numSamples - toWrite;
        int start1 = 0, size1 = 0, start2 = 0, size2 = 0;
        abstractFifo.prepareToWrite(toWrite, start1, size1, start2, size2);

        if (size1 > 0)
        {
            std::copy(left + srcOffset, left + srcOffset + size1, fifoL.data() + start1);
            std::copy(right + srcOffset, right + srcOffset + size1, fifoR.data() + start1);
        }
        if (size2 > 0)
        {
            std::copy(left + srcOffset + size1, left + srcOffset + size1 + size2, fifoL.data() + start2);
            std::copy(right + srcOffset + size1, right + srcOffset + size1 + size2, fifoR.data() + start2);
        }

        abstractFifo.finishedWrite(size1 + size2);
    }

    void updateSpectrum(float refreshRateHz = 60.0f)
    {
        if (pendingReset.exchange(false, std::memory_order_acquire))
        {
            std::fill(historyL.begin(), historyL.end(), 0.0f);
            std::fill(historyR.begin(), historyR.end(), 0.0f);
            std::fill(spectrumData.begin(), spectrumData.end(), 0.0f);
            historyWritePos = 0;
            idleFrames = 0;
        }

        const float fps = juce::jmax(1.0f, refreshRateHz);
        constexpr float attackCoeff = 0.72f;
        constexpr float releaseDbPerSec = 30.0f;
        const float releaseMult = std::pow(10.0f, -releaseDbPerSec / (20.0f * fps));

        if (!pullFromFifo())
        {
            if (++idleFrames > 3)
            {
                for (int i = 0; i < numBins; ++i)
                {
                    spectrumData[i] *= releaseMult;
                    if (spectrumData[i] < 1.0e-6f)
                        spectrumData[i] = 0.0f;
                }
            }
            return;
        }

        idleFrames = 0;

        const int firstChunk = fftSize - historyWritePos;
        for (int i = 0; i < firstChunk; ++i)
        {
            const int srcIdx = historyWritePos + i;
            fftDataL[i] = historyL[srcIdx] * hannWindow[i];
            fftDataR[i] = historyR[srcIdx] * hannWindow[i];
        }
        for (int i = 0; i < historyWritePos; ++i)
        {
            const int dstIdx = firstChunk + i;
            fftDataL[dstIdx] = historyL[i] * hannWindow[dstIdx];
            fftDataR[dstIdx] = historyR[i] * hannWindow[dstIdx];
        }

        std::fill(fftDataL.begin() + fftSize, fftDataL.end(), 0.0f);
        std::fill(fftDataR.begin() + fftSize, fftDataR.end(), 0.0f);

        fft.performFrequencyOnlyForwardTransform(fftDataL.data());
        fft.performFrequencyOnlyForwardTransform(fftDataR.data());

        constexpr float invScale = 4.0f / static_cast<float>(fftSize);

        for (int i = 0; i < numBins; ++i)
        {
            const float magL = fftDataL[i] * invScale;
            const float magR = fftDataR[i] * invScale;
            const float mag = std::sqrt(0.5f * (magL * magL + magR * magR));

            if (mag > spectrumData[i])
                spectrumData[i] += attackCoeff * (mag - spectrumData[i]);
            else
                spectrumData[i] = std::max(mag, spectrumData[i] * releaseMult);
        }
    }

    const std::vector<float>& getSpectrumData() const { return spectrumData; }
    int getFFTSize() const { return fftSize; }
    double getSampleRate() const { return sampleRate.load(std::memory_order_relaxed); }

private:
    bool pullFromFifo()
    {
        const int ready = abstractFifo.getNumReady();
        if (ready <= 0)
            return false;

        int start1 = 0, size1 = 0, start2 = 0, size2 = 0;
        abstractFifo.prepareToRead(ready, start1, size1, start2, size2);

        auto pushToHistory = [this](const float* srcL, const float* srcR, int count)
        {
            if (count >= fftSize)
            {
                const int skip = count - fftSize;
                std::copy(srcL + skip, srcL + count, historyL.data());
                std::copy(srcR + skip, srcR + count, historyR.data());
                historyWritePos = 0;
            }
            else
            {
                const int firstPart = juce::jmin(count, fftSize - historyWritePos);
                std::copy(srcL, srcL + firstPart, historyL.data() + historyWritePos);
                std::copy(srcR, srcR + firstPart, historyR.data() + historyWritePos);

                const int secondPart = count - firstPart;
                if (secondPart > 0)
                {
                    std::copy(srcL + firstPart, srcL + count, historyL.data());
                    std::copy(srcR + firstPart, srcR + count, historyR.data());
                }

                historyWritePos = (historyWritePos + count) % fftSize;
            }
        };

        if (size1 > 0)
            pushToHistory(fifoL.data() + start1, fifoR.data() + start1, size1);
        if (size2 > 0)
            pushToHistory(fifoL.data() + start2, fifoR.data() + start2, size2);

        abstractFifo.finishedRead(size1 + size2);
        return true;
    }

    juce::dsp::FFT fft;
    juce::AbstractFifo abstractFifo;
    std::vector<float> fifoL;
    std::vector<float> fifoR;

    std::vector<float> historyL;
    std::vector<float> historyR;
    std::vector<float> hannWindow;
    std::vector<float> fftDataL;
    std::vector<float> fftDataR;
    std::vector<float> spectrumData;

    int historyWritePos = 0;
    int idleFrames = 0;
    std::atomic<double> sampleRate { 44100.0 };
    std::atomic<bool> pendingReset { false };
};