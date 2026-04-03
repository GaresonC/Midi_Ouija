#pragma once
#include <cmath>
#include <JuceHeader.h>

class LFOModule
{
public:
    enum class Waveform { Sine, Triangle, Saw, Square, Random };

    void prepare(double sampleRate);
    void processSample(float externalRateMod);

    void setRate(float hz)             { rateHz = hz; }
    void setDepth(float d)             { depth = d; }
    void setWaveform(Waveform w)       { waveform = w; }
    void setModDepth(float d)          { modDepth = d; }
    void setSyncEnabled(bool s)        { syncEnabled = s; }
    void setBPM(double bpm)            { currentBPM = bpm; }

    // syncDiv: beats per full LFO cycle
    // 4bar=16, 2bar=8, 1bar=4, 1/2=2, 1/4=1, 1/8=0.5, 1/16=0.25
    void setSyncDivision(float beatsPerCycle) { syncBeatsPerCycle = beatsPerCycle; }

    float getOutput() const    { return (rawOutput * 0.5f + 0.5f) * depth; } // 0..depth
    float getRawOutput() const { return rawOutput; } // -1..1

private:
    float computeWaveform(float phase) const;

    double sr = 44100.0;
    float rateHz = 1.0f;
    float depth = 1.0f;
    float modDepth = 0.0f;
    Waveform waveform = Waveform::Sine;

    bool syncEnabled = false;
    double currentBPM = 120.0;
    float syncBeatsPerCycle = 1.0f;

    float phase = 0.0f;
    float rawOutput = 0.0f;
    float randomHoldValue = 0.0f;
    juce::Random rng;
};
