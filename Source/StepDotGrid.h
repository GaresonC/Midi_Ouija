#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

// Clickable dot grid for the step sequencer.
// Each dot toggles the corresponding seqGateN parameter.
// Active step glows orange.
class StepDotGrid : public juce::Component
{
public:
    StepDotGrid(MidiOuijaProcessor& p);
    ~StepDotGrid() override;

    void paint(juce::Graphics& g) override;
    void mouseDown(const juce::MouseEvent& e) override;

    void setCurrentStep(int step) { currentStep = step; }
    void setNumSteps(int n)       { numSteps = juce::jlimit(1, 16, n); }

private:
    MidiOuijaProcessor& processor;
    int currentStep = 0;
    int numSteps = 8;

    juce::Rectangle<float> getDotBounds(int step) const;
};
