#include "LFOModule.h"

void LFOModule::prepare(double sampleRate)
{
    sr = sampleRate;
    phase = 0.0f;
    rawOutput = 0.0f;
    randomHoldValue = 0.0f;
}

void LFOModule::processSample(float externalRateMod)
{
    float effectiveRate;

    if (syncEnabled && currentBPM > 0.0)
    {
        effectiveRate = static_cast<float>(currentBPM / (60.0 * syncBeatsPerCycle));
    }
    else
    {
        effectiveRate = rateHz;
    }

    // Apply rate modulation from another LFO
    effectiveRate *= (1.0f + externalRateMod * modDepth);
    effectiveRate = juce::jlimit(0.001f, 100.0f, effectiveRate);

    float prevPhase = phase;
    phase += static_cast<float>(effectiveRate / sr);

    // Wrap phase
    if (phase >= 1.0f)
        phase -= std::floor(phase);

    // Detect new cycle for random waveform
    if (phase < prevPhase)
        randomHoldValue = rng.nextFloat() * 2.0f - 1.0f;

    rawOutput = computeWaveform(phase);
}

float LFOModule::computeWaveform(float p) const
{
    switch (waveform)
    {
        case Waveform::Sine:
            return std::sin(p * juce::MathConstants<float>::twoPi);

        case Waveform::Triangle:
            return 4.0f * std::abs(p - 0.5f) - 1.0f;

        case Waveform::Saw:
            return 2.0f * p - 1.0f;

        case Waveform::Square:
            return p < 0.5f ? 1.0f : -1.0f;

        case Waveform::Random:
            return randomHoldValue;

        default:
            return 0.0f;
    }
}
