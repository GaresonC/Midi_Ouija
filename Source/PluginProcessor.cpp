#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MidiOuijaProcessor::MidiOuijaProcessor()
    : AudioProcessor(BusesProperties()
          .withOutput("Output", juce::AudioChannelSet::stereo(), true))
    , apvts(*this, nullptr, "Parameters", createParameterLayout())
{
}

MidiOuijaProcessor::~MidiOuijaProcessor() {}

//==============================================================================
juce::AudioProcessorValueTreeState::ParameterLayout
MidiOuijaProcessor::createParameterLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    auto hzFmt = [](float v, int) -> juce::String {
        return juce::String(v, 2) + " Hz";
    };
    auto hzParse = [](const juce::String& s) { return s.getFloatValue(); };

    auto msFmt = [](float v, int) { return juce::String(juce::roundToInt(v)) + " ms"; };
    auto msParse = [](const juce::String& s) { return s.getFloatValue(); };

    juce::StringArray waveformNames { "Sine", "Triangle", "Saw", "Square", "Random" };
    juce::StringArray clockDivNames { "1/1", "1/2", "1/4", "1/8", "1/16", "1/32", "1/4T", "1/8T", "1/16T" };
    juce::StringArray syncDivNames  { "4 Bar", "2 Bar", "1 Bar", "1/2", "1/4", "1/8", "1/16" };
    juce::StringArray noteNames     { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    juce::StringArray shSourceNames { "LFO 1", "LFO 2", "LFO 3" };

    // LFO mod source choices per LFO (excluding self)
    juce::StringArray modSource1 { "None", "LFO 2", "LFO 3" };
    juce::StringArray modSource2 { "None", "LFO 1", "LFO 3" };
    juce::StringArray modSource3 { "None", "LFO 1", "LFO 2" };
    juce::StringArray modSources[3] = { modSource1, modSource2, modSource3 };

    // --- LFO Parameters (x3) ---
    for (int i = 0; i < 3; ++i)
    {
        auto prefix = "lfo" + juce::String(i + 1);

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { prefix + "Rate", 1 }, prefix + " Rate",
            juce::NormalisableRange<float>(0.01f, 20.0f, 0.0f, 0.3f), 1.0f,
            juce::String(), juce::AudioProcessorParameter::genericParameter,
            hzFmt, hzParse));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { prefix + "Depth", 1 }, prefix + " Depth",
            juce::NormalisableRange<float>(0.0f, 1.0f), 1.0f));

        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID { prefix + "Waveform", 1 }, prefix + " Waveform",
            waveformNames, 0));

        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID { prefix + "ModSource", 1 }, prefix + " Mod Source",
            modSources[i], 0));

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { prefix + "ModDepth", 1 }, prefix + " Mod Depth",
            juce::NormalisableRange<float>(0.0f, 1.0f), 0.0f));

        params.push_back(std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID { prefix + "Sync", 1 }, prefix + " Sync", false));

        params.push_back(std::make_unique<juce::AudioParameterChoice>(
            juce::ParameterID { prefix + "SyncDiv", 1 }, prefix + " Sync Div",
            syncDivNames, 4)); // default 1/4
    }

    // --- Step Sequencer Parameters ---
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID { "seqNumSteps", 1 }, "Seq Steps", 1, 16, 8));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "seqClockDiv", 1 }, "Seq Clock Div",
        clockDivNames, 2)); // default 1/4

    for (int i = 0; i < StepSequencer::kMaxSteps; ++i)
    {
        auto idx = juce::String(i + 1);

        params.push_back(std::make_unique<juce::AudioParameterBool>(
            juce::ParameterID { "seqGate" + idx, 1 }, "Step " + idx + " Gate",
            i < 8)); // first 8 default on

        params.push_back(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { "seqProb" + idx, 1 }, "Step " + idx + " Prob",
            juce::NormalisableRange<float>(0.0f, 1.0f), 1.0f));

        params.push_back(std::make_unique<juce::AudioParameterInt>(
            juce::ParameterID { "seqVel" + idx, 1 }, "Step " + idx + " Vel",
            1, 127, 100));
    }

    // --- Sample & Hold ---
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "shSource", 1 }, "S&H Source",
        shSourceNames, 0));

    // --- Quantizer ---
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "qtzRoot", 1 }, "Root Note",
        noteNames, 0));

    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        juce::ParameterID { "qtzScale", 1 }, "Scale",
        Quantizer::getScaleNames(), 1)); // default Major

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID { "qtzOctMin", 1 }, "Oct Min", 0, 8, 3));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID { "qtzOctMax", 1 }, "Oct Max", 0, 8, 5));

    // --- Envelope ---
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "envAttack", 1 }, "Env Attack",
        juce::NormalisableRange<float>(1.0f, 5000.0f, 0.0f, 0.3f), 10.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        msFmt, msParse));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "envDecay", 1 }, "Env Decay",
        juce::NormalisableRange<float>(1.0f, 5000.0f, 0.0f, 0.3f), 100.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        msFmt, msParse));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "envSustain", 1 }, "Env Sustain",
        juce::NormalisableRange<float>(0.0f, 1.0f), 0.7f));

    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "envRelease", 1 }, "Env Release",
        juce::NormalisableRange<float>(1.0f, 5000.0f, 0.0f, 0.3f), 200.0f,
        juce::String(), juce::AudioProcessorParameter::genericParameter,
        msFmt, msParse));

    // --- Output ---
    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID { "outChannel", 1 }, "MIDI Channel", 1, 16, 1));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID { "outVelMin", 1 }, "Vel Min", 1, 127, 40));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID { "outVelMax", 1 }, "Vel Max", 1, 127, 127));

    params.push_back(std::make_unique<juce::AudioParameterInt>(
        juce::ParameterID { "outCCNum", 1 }, "CC Number", 0, 127, 1));

    params.push_back(std::make_unique<juce::AudioParameterBool>(
        juce::ParameterID { "outCCEnabled", 1 }, "CC Enabled", false));

    return { params.begin(), params.end() };
}

//==============================================================================
void MidiOuijaProcessor::prepareToPlay(double sampleRate, int /*samplesPerBlock*/)
{
    sr = sampleRate;

    for (auto& l : lfo)
        l.prepare(sampleRate);

    sequencer.prepare(sampleRate);
    sampleAndHold.prepare();
    envelope.prepare(sampleRate);

    // Build initial quantizer note table
    quantizer.setRootNote(static_cast<int>(apvts.getRawParameterValue("qtzRoot")->load()));
    quantizer.setScale(static_cast<Quantizer::Scale>(
        static_cast<int>(apvts.getRawParameterValue("qtzScale")->load())));
    quantizer.setOctaveRange(
        static_cast<int>(apvts.getRawParameterValue("qtzOctMin")->load()),
        static_cast<int>(apvts.getRawParameterValue("qtzOctMax")->load()));

    activeNote = -1;
    wasPlaying = false;
}

void MidiOuijaProcessor::releaseResources()
{
    activeNote = -1;
}

bool MidiOuijaProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

//==============================================================================
void MidiOuijaProcessor::processBlock(juce::AudioBuffer<float>& buffer,
                                       juce::MidiBuffer& midiMessages)
{
    buffer.clear();
    midiMessages.clear();

    int numSamples = buffer.getNumSamples();
    if (numSamples == 0) return;

    // --- Read transport ---
    double bpm = 120.0;
    double ppqPosition = 0.0;
    bool isPlaying = false;

    if (auto* ph = getPlayHead())
    {
        auto pos = ph->getPosition();
        if (pos.hasValue())
        {
            if (pos->getBpm().hasValue())
                bpm = *pos->getBpm();
            if (pos->getPpqPosition().hasValue())
                ppqPosition = *pos->getPpqPosition();
            isPlaying = pos->getIsPlaying();
        }
    }

    // --- Read parameters (block rate) ---
    // LFO sync division mapping: 4bar=16, 2bar=8, 1bar=4, 1/2=2, 1/4=1, 1/8=0.5, 1/16=0.25
    static const float syncDivBeats[] = { 16.0f, 8.0f, 4.0f, 2.0f, 1.0f, 0.5f, 0.25f };

    float lfoRate[3], lfoDepth[3], lfoModDepth[3];
    int   lfoWaveform[3], lfoModSource[3], lfoSyncDiv[3];
    bool  lfoSync[3];

    for (int i = 0; i < 3; ++i)
    {
        auto prefix = "lfo" + juce::String(i + 1);
        lfoRate[i]     = apvts.getRawParameterValue(prefix + "Rate")->load();
        lfoDepth[i]    = apvts.getRawParameterValue(prefix + "Depth")->load();
        lfoWaveform[i] = static_cast<int>(apvts.getRawParameterValue(prefix + "Waveform")->load());
        lfoModSource[i]= static_cast<int>(apvts.getRawParameterValue(prefix + "ModSource")->load());
        lfoModDepth[i] = apvts.getRawParameterValue(prefix + "ModDepth")->load();
        lfoSync[i]     = apvts.getRawParameterValue(prefix + "Sync")->load() >= 0.5f;
        lfoSyncDiv[i]  = static_cast<int>(apvts.getRawParameterValue(prefix + "SyncDiv")->load());
    }

    // Update LFO modules
    for (int i = 0; i < 3; ++i)
    {
        lfo[i].setRate(lfoRate[i]);
        lfo[i].setDepth(lfoDepth[i]);
        lfo[i].setWaveform(static_cast<LFOModule::Waveform>(lfoWaveform[i]));
        lfo[i].setModDepth(lfoModDepth[i]);
        lfo[i].setSyncEnabled(lfoSync[i]);
        lfo[i].setBPM(bpm);
        int divIdx = juce::jlimit(0, 6, lfoSyncDiv[i]);
        lfo[i].setSyncDivision(syncDivBeats[divIdx]);
    }

    // Step sequencer params
    int seqNumSteps = static_cast<int>(apvts.getRawParameterValue("seqNumSteps")->load());
    int seqClockDivIdx = static_cast<int>(apvts.getRawParameterValue("seqClockDiv")->load());
    sequencer.setNumSteps(seqNumSteps);
    sequencer.setClockDivision(static_cast<StepSequencer::ClockDiv>(seqClockDivIdx));

    for (int i = 0; i < StepSequencer::kMaxSteps; ++i)
    {
        auto idx = juce::String(i + 1);
        sequencer.setStepGate(i, apvts.getRawParameterValue("seqGate" + idx)->load() >= 0.5f);
        sequencer.setStepProbability(i, apvts.getRawParameterValue("seqProb" + idx)->load());
        sequencer.setStepVelocity(i, static_cast<int>(apvts.getRawParameterValue("seqVel" + idx)->load()));
    }

    // S&H source
    int shSourceIdx = static_cast<int>(apvts.getRawParameterValue("shSource")->load());
    shSourceIdx = juce::jlimit(0, 2, shSourceIdx);

    // Quantizer
    quantizer.setRootNote(static_cast<int>(apvts.getRawParameterValue("qtzRoot")->load()));
    quantizer.setScale(static_cast<Quantizer::Scale>(
        static_cast<int>(apvts.getRawParameterValue("qtzScale")->load())));
    quantizer.setOctaveRange(
        static_cast<int>(apvts.getRawParameterValue("qtzOctMin")->load()),
        static_cast<int>(apvts.getRawParameterValue("qtzOctMax")->load()));

    // Envelope
    envelope.setAttack(apvts.getRawParameterValue("envAttack")->load());
    envelope.setDecay(apvts.getRawParameterValue("envDecay")->load());
    envelope.setSustain(apvts.getRawParameterValue("envSustain")->load());
    envelope.setRelease(apvts.getRawParameterValue("envRelease")->load());

    // Output
    int  outChannel  = static_cast<int>(apvts.getRawParameterValue("outChannel")->load());
    int  velMin      = static_cast<int>(apvts.getRawParameterValue("outVelMin")->load());
    int  velMax      = static_cast<int>(apvts.getRawParameterValue("outVelMax")->load());
    int  ccNum       = static_cast<int>(apvts.getRawParameterValue("outCCNum")->load());
    bool ccEnabled   = apvts.getRawParameterValue("outCCEnabled")->load() >= 0.5f;
    int  midiChannel = juce::jlimit(1, 16, outChannel);

    if (velMin > velMax) std::swap(velMin, velMax);

    // --- Handle transport stop ---
    if (!isPlaying && wasPlaying && activeNote >= 0)
    {
        midiMessages.addEvent(juce::MidiMessage::noteOff(midiChannel, activeNote, (juce::uint8)0), 0);
        activeNote = -1;
        envelope.gateOff();
    }
    wasPlaying = isPlaying;

    // --- Mod source index mapping ---
    // ModSource choice 0 = None, 1 = first other LFO, 2 = second other LFO
    // LFO 1: None/LFO2/LFO3 → indices -1, 1, 2
    // LFO 2: None/LFO1/LFO3 → indices -1, 0, 2
    // LFO 3: None/LFO1/LFO2 → indices -1, 0, 1
    auto resolveModSource = [](int lfoIdx, int choice) -> int {
        if (choice == 0) return -1; // None
        // Build list of other LFO indices
        int others[2];
        int count = 0;
        for (int j = 0; j < 3; ++j)
            if (j != lfoIdx) others[count++] = j;
        return others[choice - 1];
    };

    // --- Per-sample loop ---
    double samplesPerBeat = (bpm > 0.0) ? (sr * 60.0 / bpm) : sr;

    for (int i = 0; i < numSamples; ++i)
    {
        // Resolve cross-modulation using previous sample's output
        float modInput[3] = { 0.0f, 0.0f, 0.0f };
        for (int l = 0; l < 3; ++l)
        {
            int srcIdx = resolveModSource(l, lfoModSource[l]);
            if (srcIdx >= 0)
                modInput[l] = lfo[srcIdx].getRawOutput();
        }

        // Advance LFOs
        for (int l = 0; l < 3; ++l)
            lfo[l].processSample(modInput[l]);

        // Advance sequencer
        double samplePpq = ppqPosition + (static_cast<double>(i) / samplesPerBeat);
        sequencer.advanceSample(bpm, samplePpq, isPlaying);

        bool risingEdge  = sequencer.getGateRisingEdge();
        bool fallingEdge = sequencer.getGateFallingEdge();

        // On rising edge: S&H capture, quantize, note-on
        if (risingEdge)
        {
            float lfoValue = lfo[shSourceIdx].getOutput();
            sampleAndHold.processSample(lfoValue, true);

            int newNote = quantizer.quantize(sampleAndHold.getOutput());

            // Note-off for previous note
            if (activeNote >= 0)
                midiMessages.addEvent(juce::MidiMessage::noteOff(midiChannel, activeNote, (juce::uint8)0), i);

            // Trigger envelope
            envelope.gateOn();

            // Velocity from envelope peak (use envelope output — it's at attack start, so use step velocity)
            int stepVel = sequencer.getCurrentStepVelocity();
            float velNorm = static_cast<float>(stepVel) / 127.0f;
            int velocity = velMin + juce::roundToInt(velNorm * static_cast<float>(velMax - velMin));
            velocity = juce::jlimit(1, 127, velocity);

            // Note-on
            midiMessages.addEvent(juce::MidiMessage::noteOn(midiChannel, newNote, (juce::uint8)velocity), i);
            activeNote = newNote;
        }
        else
        {
            sampleAndHold.processSample(lfo[shSourceIdx].getOutput(), false);
        }

        // On falling edge: trigger release
        if (fallingEdge)
            envelope.gateOff();

        // Advance envelope
        float envValue = envelope.processSample();

        // When envelope finishes release: note-off
        if (activeNote >= 0 && envelope.getState() == EnvelopeGenerator::State::Idle)
        {
            midiMessages.addEvent(juce::MidiMessage::noteOff(midiChannel, activeNote, (juce::uint8)0), i);
            activeNote = -1;
        }

        // CC output (thinned)
        if (ccEnabled && (i % 32 == 0))
        {
            int ccValue = juce::jlimit(0, 127, juce::roundToInt(envValue * 127.0f));
            midiMessages.addEvent(juce::MidiMessage::controllerEvent(midiChannel, ccNum, ccValue), i);
        }
    }

    // --- Store UI feedback ---
    currentStepAtomic.store(sequencer.getCurrentStep());
    lfo1OutputAtomic.store(lfo[0].getRawOutput());
    lfo2OutputAtomic.store(lfo[1].getRawOutput());
    lfo3OutputAtomic.store(lfo[2].getRawOutput());
    envOutputAtomic.store(envelope.getOutput());
    gateStateAtomic.store(sequencer.getGateState() ? 1.0f : 0.0f);
}

//==============================================================================
void MidiOuijaProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    auto xml = state.createXml();

    // Save view mode
    xml->setAttribute("simpleViewMode", simpleViewMode.load() ? 1 : 0);

    copyXmlToBinary(*xml, destData);
}

void MidiOuijaProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    auto xml = getXmlFromBinary(data, sizeInBytes);
    if (xml != nullptr)
    {
        if (xml->hasTagName(apvts.state.getType()))
        {
            simpleViewMode.store(xml->getIntAttribute("simpleViewMode", 0) != 0);
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
        }
    }
}

//==============================================================================
juce::AudioProcessorEditor* MidiOuijaProcessor::createEditor()
{
    return new MidiOuijaEditor(*this);
}

//==============================================================================
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MidiOuijaProcessor();
}
