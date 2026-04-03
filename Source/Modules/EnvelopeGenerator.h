#pragma once

class EnvelopeGenerator
{
public:
    enum class State { Idle, Attack, Decay, Sustain, Release };

    void prepare(double sampleRate);
    float processSample();

    void gateOn();
    void gateOff();

    void setAttack(float ms)   { attackMs  = ms > 0.1f ? ms : 0.1f; recalcRates(); }
    void setDecay(float ms)    { decayMs   = ms > 0.1f ? ms : 0.1f; recalcRates(); }
    void setSustain(float lvl) { sustainLevel = lvl; recalcRates(); }
    void setRelease(float ms)  { releaseMs = ms > 0.1f ? ms : 0.1f; recalcRates(); }

    float getOutput() const { return output; }
    State getState() const  { return state; }
    bool  isActive() const  { return state != State::Idle; }

private:
    void recalcRates();

    double sr = 44100.0;
    State state = State::Idle;
    float output = 0.0f;

    float attackMs = 10.0f;
    float decayMs = 100.0f;
    float sustainLevel = 0.7f;
    float releaseMs = 200.0f;

    float attackRate = 0.0f;
    float decayRate = 0.0f;
    float releaseRate = 0.0f;
};
