#include "StepSequencer.h"
#include <cmath>

void StepSequencer::prepare(double sampleRate)
{
    sr = sampleRate;
    currentStep = 0;
    currentGateState = false;
    prevGateState = false;
    risingEdge = false;
    fallingEdge = false;
    prevPpq = -1.0;

    gates.fill(true);
    probabilities.fill(1.0f);
    velocities.fill(100);

    // Default: first 8 steps on
    for (int i = 8; i < kMaxSteps; ++i)
        gates[i] = false;
}

float StepSequencer::getBeatsPerStep(ClockDiv div)
{
    switch (div)
    {
        case ClockDiv::Whole:             return 4.0f;
        case ClockDiv::Half:              return 2.0f;
        case ClockDiv::Quarter:           return 1.0f;
        case ClockDiv::Eighth:            return 0.5f;
        case ClockDiv::Sixteenth:         return 0.25f;
        case ClockDiv::ThirtySecond:      return 0.125f;
        case ClockDiv::QuarterTriplet:    return 2.0f / 3.0f;
        case ClockDiv::EighthTriplet:     return 1.0f / 3.0f;
        case ClockDiv::SixteenthTriplet:  return 1.0f / 6.0f;
        default:                          return 1.0f;
    }
}

void StepSequencer::advanceSample(double bpm, double ppqPosition, bool isPlaying)
{
    risingEdge = false;
    fallingEdge = false;

    if (!isPlaying || bpm <= 0.0 || numSteps <= 0)
    {
        prevPpq = ppqPosition;
        return;
    }

    float beatsPerStep = getBeatsPerStep(clockDiv);

    // Detect large ppq discontinuity (loop, rewind)
    if (prevPpq >= 0.0 && std::abs(ppqPosition - prevPpq) > beatsPerStep * 2.0)
    {
        prevGateState = false;
        currentGateState = false;
    }
    prevPpq = ppqPosition;

    // Calculate step position
    double stepPositionFloat = ppqPosition / beatsPerStep;

    // Handle negative ppq gracefully
    int rawStep = static_cast<int>(std::floor(stepPositionFloat));
    int newStep = ((rawStep % numSteps) + numSteps) % numSteps;

    // Fractional position within current step (0..1)
    double fractional = stepPositionFloat - std::floor(stepPositionFloat);

    // Detect step change for probability check
    if (newStep != currentStep)
    {
        currentStep = newStep;
        // Roll probability on new step
        stepProbPassed = (rng.nextFloat() < probabilities[currentStep]);
    }

    // Gate is HIGH when in first half of step AND step gate is enabled AND probability passed
    bool gateHigh = (fractional < 0.5) && gates[currentStep] && stepProbPassed;

    prevGateState = currentGateState;
    currentGateState = gateHigh;

    risingEdge  = currentGateState && !prevGateState;
    fallingEdge = !currentGateState && prevGateState;
}
