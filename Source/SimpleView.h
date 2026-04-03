#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "StepDotGrid.h"

class SimpleView : public juce::Component
{
public:
    SimpleView(MidiOuijaProcessor& p);
    ~SimpleView() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void updateFromProcessor();
    void createAttachments();
    void destroyAttachments();

private:
    MidiOuijaProcessor& processor;

    juce::Slider lfo1RateKnob, lfo2RateKnob, lfo3RateKnob;
    juce::Label  lfo1RateLabel, lfo2RateLabel, lfo3RateLabel;
    juce::Label  scaleInfoLabel;

    StepDotGrid dotGrid;

    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    std::unique_ptr<SliderAtt> lfo1RateAtt, lfo2RateAtt, lfo3RateAtt;

    void setupKnob(juce::Slider& s, juce::Label& l, const juce::String& name);
};
