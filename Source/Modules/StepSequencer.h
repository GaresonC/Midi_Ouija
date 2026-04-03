#pragma once
#include <JuceHeader.h>
#include <array>

class StepSequencer
{
public:
    static constexpr int kMaxSteps = 16;

    enum class ClockDiv
    {
        Whole,          // 4 beats
        Half,           // 2 beats
        Quarter,        // 1 beat
        Eighth,         // 0.5 beats
        Sixteenth,      // 0.25 beats
        ThirtySecond,   // 0.125 beats
        QuarterTriplet, // 2/3 beat
        EighthTriplet,  // 1/3 beat
        SixteenthTriplet // 1/6 beat
    };

    void prepare(double sampleRate);
    void advanceSample(double bpm, double ppqPosition, bool isPlaying);

    void setNumSteps(int n)                      { numSteps = juce::jlimit(1, kMaxSteps, n); }
    void setClockDivision(ClockDiv d)             { clockDiv = d; }
    void setStepGate(int step, bool on)           { if (step >= 0 && step < kMaxSteps) gates[step] = on; }
    void setStepProbability(int step, float prob)  { if (step >= 0 && step < kMaxSteps) probabilities[step] = prob; }
    void setStepVelocity(int step, int vel)        { if (step >= 0 && step < kMaxSteps) velocities[step] = vel; }

    bool getGateRisingEdge() const  { return risingEdge; }
    bool getGateFallingEdge() const { return fallingEdge; }
    bool getGateState() const       { return currentGateState; }
    int  getCurrentStep() const     { return currentStep; }
    int  getCurrentStepVelocity() const { return velocities[currentStep]; }

    static float getBeatsPerStep(ClockDiv div);

private:
    double sr = 44100.0;
    int numSteps = 8;
    ClockDiv clockDiv = ClockDiv::Quarter;

    std::array<bool, kMaxSteps>  gates{};
    std::array<float, kMaxSteps> probabilities{};
    std::array<int, kMaxSteps>   velocities{};

    int  currentStep = 0;
    bool currentGateState = false;
    bool prevGateState = false;
    bool risingEdge = false;
    bool fallingEdge = false;
    bool stepProbPassed = true;

    double prevPpq = -1.0;
    juce::Random rng;
};
