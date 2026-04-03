#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "DetailView.h"
#include "SimpleView.h"

class MidiOuijaLookAndFeel : public juce::LookAndFeel_V4
{
public:
    void drawRotarySlider(juce::Graphics& g,
                          int x, int y, int width, int height,
                          float sliderPos,
                          float startAngle, float endAngle,
                          juce::Slider& slider) override;
};

class MidiOuijaEditor : public juce::AudioProcessorEditor,
                         private juce::Timer
{
public:
    explicit MidiOuijaEditor(MidiOuijaProcessor&);
    ~MidiOuijaEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;
    void switchView(bool simple);

    MidiOuijaLookAndFeel lookAndFeel;
    MidiOuijaProcessor& processor;

    DetailView detailView;
    SimpleView simpleView;

    juce::TextButton viewToggleBtn { "Simple" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiOuijaEditor)
};
