#pragma once
#include <JuceHeader.h>
#include "Modules/LFOModule.h"
#include "Modules/StepSequencer.h"
#include "Modules/SampleAndHold.h"
#include "Modules/Quantizer.h"
#include "Modules/EnvelopeGenerator.h"

class MidiOuijaProcessor : public juce::AudioProcessor
{
public:
    MidiOuijaProcessor();
    ~MidiOuijaProcessor() override;

    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override { return true; }

    const juce::String getName() const override { return JucePlugin_Name; }
    bool acceptsMidi()  const override { return false; }
    bool producesMidi() const override { return true; }
    bool isMidiEffect() const override { return false; }
    double getTailLengthSeconds() const override { return 0.0; }

    int  getNumPrograms()    override { return 1; }
    int  getCurrentProgram() override { return 0; }
    void setCurrentProgram(int) override {}
    const juce::String getProgramName(int) override { return {}; }
    void changeProgramName(int, const juce::String&) override {}

    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;

    juce::AudioProcessorValueTreeState apvts;

    // Atomic feedback for UI
    std::atomic<int>   currentStepAtomic { 0 };
    std::atomic<float> lfo1OutputAtomic  { 0.0f };
    std::atomic<float> lfo2OutputAtomic  { 0.0f };
    std::atomic<float> lfo3OutputAtomic  { 0.0f };
    std::atomic<float> envOutputAtomic   { 0.0f };
    std::atomic<float> gateStateAtomic   { 0.0f };

    // View mode (persisted but not an audio parameter)
    std::atomic<bool> simpleViewMode { false };

private:
    static juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();

    // Modules
    LFOModule lfo[3];
    StepSequencer sequencer;
    SampleAndHold sampleAndHold;
    Quantizer quantizer;
    EnvelopeGenerator envelope;

    // Active note tracking
    int activeNote = -1;
    bool wasPlaying = false;
    double sr = 44100.0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MidiOuijaProcessor)
};
