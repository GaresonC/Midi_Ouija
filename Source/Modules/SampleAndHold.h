#pragma once

class SampleAndHold
{
public:
    void prepare() { heldValue = 0.5f; }

    void processSample(float inputValue, bool trigger)
    {
        if (trigger)
            heldValue = inputValue;
    }

    float getOutput() const { return heldValue; }

private:
    float heldValue = 0.5f;
};
