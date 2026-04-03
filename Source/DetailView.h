#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"
#include "StepDotGrid.h"

class DetailView : public juce::Component
{
public:
    DetailView(MidiOuijaProcessor& p);
    ~DetailView() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

    void updateFromProcessor();
    void createAttachments();
    void destroyAttachments();

private:
    MidiOuijaProcessor& processor;

    // LFO controls (x3)
    struct LFOPanel {
        juce::Slider rateKnob, depthKnob, modDepthKnob;
        juce::Label  rateLabel, depthLabel, modDepthLabel;
        juce::ComboBox waveformBox, modSourceBox, syncDivBox;
        juce::ToggleButton syncToggle { "Sync" };

        using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
        using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
        using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;

        std::unique_ptr<SliderAtt> rateAtt, depthAtt, modDepthAtt;
        std::unique_ptr<ComboAtt>  waveformAtt, modSourceAtt, syncDivAtt;
        std::unique_ptr<ButtonAtt> syncAtt;
    };
    LFOPanel lfoPanels[3];

    // Quantizer
    juce::ComboBox rootBox, scaleBox;
    juce::Slider   octMinSlider, octMaxSlider;
    juce::Label    rootLabel, scaleLabel, octMinLabel, octMaxLabel;

    // Envelope
    juce::Slider envAttackKnob, envDecayKnob, envSustainKnob, envReleaseKnob;
    juce::Label  envAttackLabel, envDecayLabel, envSustainLabel, envReleaseLabel;

    // Step sequencer
    StepDotGrid dotGrid;
    juce::Slider   seqNumStepsSlider;
    juce::ComboBox seqClockDivBox;
    juce::ComboBox shSourceBox;
    juce::Label    seqNumStepsLabel, seqClockDivLabel, shSourceLabel;

    // Per-step velocity sliders
    juce::Slider stepVelSliders[16];
    juce::Slider stepProbSliders[16];

    // Output
    juce::Slider outChannelSlider, outVelMinSlider, outVelMaxSlider, outCCNumSlider;
    juce::Label  outChannelLabel, outVelMinLabel, outVelMaxLabel, outCCNumLabel;
    juce::ToggleButton outCCEnabledToggle { "CC" };

    // Attachments
    using SliderAtt = juce::AudioProcessorValueTreeState::SliderAttachment;
    using ComboAtt  = juce::AudioProcessorValueTreeState::ComboBoxAttachment;
    using ButtonAtt = juce::AudioProcessorValueTreeState::ButtonAttachment;

    std::unique_ptr<ComboAtt> rootAtt, scaleAtt, seqClockDivAtt, shSourceAtt;
    std::unique_ptr<SliderAtt> octMinAtt, octMaxAtt;
    std::unique_ptr<SliderAtt> envAttackAtt, envDecayAtt, envSustainAtt, envReleaseAtt;
    std::unique_ptr<SliderAtt> seqNumStepsAtt;
    std::unique_ptr<SliderAtt> outChannelAtt, outVelMinAtt, outVelMaxAtt, outCCNumAtt;
    std::unique_ptr<ButtonAtt> outCCEnabledAtt;

    std::unique_ptr<SliderAtt> stepVelAtts[16];
    std::unique_ptr<SliderAtt> stepProbAtts[16];

    // Per-step gate buttons
    juce::ToggleButton stepGateButtons[16];
    std::unique_ptr<ButtonAtt> stepGateAtts[16];

    void setupKnob(juce::Slider& s, juce::Label& l, const juce::String& name);
    void setupSmallKnob(juce::Slider& s);
    void drawSectionBox(juce::Graphics& g, juce::Rectangle<int> bounds, const juce::String& title);
};
