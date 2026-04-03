#include "EnvelopeGenerator.h"
#include <algorithm>

void EnvelopeGenerator::prepare(double sampleRate)
{
    sr = sampleRate;
    state = State::Idle;
    output = 0.0f;
    recalcRates();
}

void EnvelopeGenerator::recalcRates()
{
    float attackSamples  = static_cast<float>(attackMs  * 0.001 * sr);
    float decaySamples   = static_cast<float>(decayMs   * 0.001 * sr);
    float releaseSamples = static_cast<float>(releaseMs * 0.001 * sr);

    attackRate  = 1.0f / std::max(1.0f, attackSamples);
    decayRate   = (1.0f - sustainLevel) / std::max(1.0f, decaySamples);
    releaseRate = sustainLevel / std::max(1.0f, releaseSamples);

    // If sustain is 0, release from wherever we are
    if (sustainLevel <= 0.001f)
        releaseRate = 1.0f / std::max(1.0f, releaseSamples);
}

void EnvelopeGenerator::gateOn()
{
    state = State::Attack;
}

void EnvelopeGenerator::gateOff()
{
    if (state != State::Idle)
        state = State::Release;
}

float EnvelopeGenerator::processSample()
{
    switch (state)
    {
        case State::Idle:
            output = 0.0f;
            break;

        case State::Attack:
            output += attackRate;
            if (output >= 1.0f)
            {
                output = 1.0f;
                state = State::Decay;
            }
            break;

        case State::Decay:
            output -= decayRate;
            if (output <= sustainLevel)
            {
                output = sustainLevel;
                state = State::Sustain;
            }
            break;

        case State::Sustain:
            output = sustainLevel;
            break;

        case State::Release:
            output -= releaseRate;
            if (output <= 0.0f)
            {
                output = 0.0f;
                state = State::Idle;
            }
            break;
    }

    return output;
}
