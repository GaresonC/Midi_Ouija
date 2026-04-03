#include "DetailView.h"

static const auto kBg       = juce::Colour(0xff141414);
static const auto kPanel    = juce::Colour(0xff222222);
static const auto kAccent   = juce::Colour(0xffff6600);
static const auto kText     = juce::Colour(0xffe0e0e0);
static const auto kSubText  = juce::Colour(0xff888888);

DetailView::DetailView(MidiOuijaProcessor& p)
    : processor(p), dotGrid(p)
{
    // --- LFO Panels ---
    juce::StringArray waveforms { "Sine", "Tri", "Saw", "Sq", "Rand" };
    juce::StringArray syncDivs  { "4 Bar", "2 Bar", "1 Bar", "1/2", "1/4", "1/8", "1/16" };
    juce::StringArray modSources[3] = {
        { "None", "LFO 2", "LFO 3" },
        { "None", "LFO 1", "LFO 3" },
        { "None", "LFO 1", "LFO 2" }
    };

    for (int i = 0; i < 3; ++i)
    {
        auto& lp = lfoPanels[i];
        auto name = "LFO " + juce::String(i + 1);

        setupKnob(lp.rateKnob, lp.rateLabel, "Rate");
        setupKnob(lp.depthKnob, lp.depthLabel, "Depth");
        setupKnob(lp.modDepthKnob, lp.modDepthLabel, "Mod");

        lp.waveformBox.addItemList(waveforms, 1);
        lp.waveformBox.setColour(juce::ComboBox::backgroundColourId, kPanel);
        lp.waveformBox.setColour(juce::ComboBox::textColourId, kText);
        addAndMakeVisible(lp.waveformBox);

        lp.modSourceBox.addItemList(modSources[i], 1);
        lp.modSourceBox.setColour(juce::ComboBox::backgroundColourId, kPanel);
        lp.modSourceBox.setColour(juce::ComboBox::textColourId, kText);
        addAndMakeVisible(lp.modSourceBox);

        lp.syncDivBox.addItemList(syncDivs, 1);
        lp.syncDivBox.setColour(juce::ComboBox::backgroundColourId, kPanel);
        lp.syncDivBox.setColour(juce::ComboBox::textColourId, kText);
        addAndMakeVisible(lp.syncDivBox);

        lp.syncToggle.setColour(juce::ToggleButton::tickColourId, kAccent);
        lp.syncToggle.setColour(juce::ToggleButton::textColourId, kText);
        addAndMakeVisible(lp.syncToggle);
    }

    // --- Quantizer ---
    juce::StringArray noteNames { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    rootBox.addItemList(noteNames, 1);
    rootBox.setColour(juce::ComboBox::backgroundColourId, kPanel);
    rootBox.setColour(juce::ComboBox::textColourId, kText);
    addAndMakeVisible(rootBox);
    rootLabel.setText("Root", juce::dontSendNotification);
    rootLabel.setColour(juce::Label::textColourId, kSubText);
    rootLabel.setFont(juce::Font(11.0f));
    addAndMakeVisible(rootLabel);

    scaleBox.addItemList(Quantizer::getScaleNames(), 1);
    scaleBox.setColour(juce::ComboBox::backgroundColourId, kPanel);
    scaleBox.setColour(juce::ComboBox::textColourId, kText);
    addAndMakeVisible(scaleBox);
    scaleLabel.setText("Scale", juce::dontSendNotification);
    scaleLabel.setColour(juce::Label::textColourId, kSubText);
    scaleLabel.setFont(juce::Font(11.0f));
    addAndMakeVisible(scaleLabel);

    setupKnob(octMinSlider, octMinLabel, "Oct Lo");
    setupKnob(octMaxSlider, octMaxLabel, "Oct Hi");

    // --- Envelope ---
    setupKnob(envAttackKnob,  envAttackLabel,  "A");
    setupKnob(envDecayKnob,   envDecayLabel,   "D");
    setupKnob(envSustainKnob, envSustainLabel, "S");
    setupKnob(envReleaseKnob, envReleaseLabel, "R");

    // --- Step Sequencer ---
    addAndMakeVisible(dotGrid);

    setupKnob(seqNumStepsSlider, seqNumStepsLabel, "Steps");
    seqNumStepsSlider.setSliderStyle(juce::Slider::IncDecButtons);
    seqNumStepsSlider.setTextBoxStyle(juce::Slider::TextBoxLeft, false, 30, 20);

    seqClockDivBox.addItemList({ "1/1", "1/2", "1/4", "1/8", "1/16", "1/32", "1/4T", "1/8T", "1/16T" }, 1);
    seqClockDivBox.setColour(juce::ComboBox::backgroundColourId, kPanel);
    seqClockDivBox.setColour(juce::ComboBox::textColourId, kText);
    addAndMakeVisible(seqClockDivBox);
    seqClockDivLabel.setText("Clock", juce::dontSendNotification);
    seqClockDivLabel.setColour(juce::Label::textColourId, kSubText);
    seqClockDivLabel.setFont(juce::Font(11.0f));
    addAndMakeVisible(seqClockDivLabel);

    shSourceBox.addItemList({ "LFO 1", "LFO 2", "LFO 3" }, 1);
    shSourceBox.setColour(juce::ComboBox::backgroundColourId, kPanel);
    shSourceBox.setColour(juce::ComboBox::textColourId, kText);
    addAndMakeVisible(shSourceBox);
    shSourceLabel.setText("S&H Src", juce::dontSendNotification);
    shSourceLabel.setColour(juce::Label::textColourId, kSubText);
    shSourceLabel.setFont(juce::Font(11.0f));
    addAndMakeVisible(shSourceLabel);

    // Per-step controls
    for (int i = 0; i < 16; ++i)
    {
        setupSmallKnob(stepVelSliders[i]);
        setupSmallKnob(stepProbSliders[i]);

        stepGateButtons[i].setColour(juce::ToggleButton::tickColourId, kAccent);
        addAndMakeVisible(stepGateButtons[i]);
    }

    // --- Output ---
    setupKnob(outChannelSlider, outChannelLabel, "Ch");
    outChannelSlider.setSliderStyle(juce::Slider::IncDecButtons);
    outChannelSlider.setTextBoxStyle(juce::Slider::TextBoxLeft, false, 30, 20);

    setupKnob(outVelMinSlider, outVelMinLabel, "Vel Lo");
    setupKnob(outVelMaxSlider, outVelMaxLabel, "Vel Hi");
    setupKnob(outCCNumSlider,  outCCNumLabel,  "CC #");
    outCCNumSlider.setSliderStyle(juce::Slider::IncDecButtons);
    outCCNumSlider.setTextBoxStyle(juce::Slider::TextBoxLeft, false, 30, 20);

    outCCEnabledToggle.setColour(juce::ToggleButton::tickColourId, kAccent);
    outCCEnabledToggle.setColour(juce::ToggleButton::textColourId, kText);
    addAndMakeVisible(outCCEnabledToggle);
}

DetailView::~DetailView()
{
    destroyAttachments();
}

void DetailView::setupKnob(juce::Slider& s, juce::Label& l, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 16);
    s.setColour(juce::Slider::rotarySliderFillColourId, kAccent);
    s.setColour(juce::Slider::textBoxTextColourId, kText);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(s);

    l.setText(name, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setColour(juce::Label::textColourId, kSubText);
    l.setFont(juce::Font(11.0f));
    addAndMakeVisible(l);
}

void DetailView::setupSmallKnob(juce::Slider& s)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::NoTextBox, true, 0, 0);
    s.setColour(juce::Slider::rotarySliderFillColourId, kAccent);
    addAndMakeVisible(s);
}

void DetailView::drawSectionBox(juce::Graphics& g, juce::Rectangle<int> bounds, const juce::String& title)
{
    g.setColour(kPanel);
    g.fillRoundedRectangle(bounds.toFloat(), 4.0f);
    g.setColour(kAccent.withAlpha(0.4f));
    g.drawRoundedRectangle(bounds.toFloat(), 4.0f, 1.0f);
    g.setColour(kText);
    g.setFont(juce::Font(12.0f, juce::Font::bold));
    g.drawText(title, bounds.getX() + 6, bounds.getY() + 2, bounds.getWidth() - 12, 16,
               juce::Justification::centredLeft);
}

void DetailView::createAttachments()
{
    for (int i = 0; i < 3; ++i)
    {
        auto prefix = "lfo" + juce::String(i + 1);
        auto& lp = lfoPanels[i];
        lp.rateAtt      = std::make_unique<SliderAtt>(processor.apvts, prefix + "Rate", lp.rateKnob);
        lp.depthAtt     = std::make_unique<SliderAtt>(processor.apvts, prefix + "Depth", lp.depthKnob);
        lp.modDepthAtt  = std::make_unique<SliderAtt>(processor.apvts, prefix + "ModDepth", lp.modDepthKnob);
        lp.waveformAtt  = std::make_unique<ComboAtt>(processor.apvts, prefix + "Waveform", lp.waveformBox);
        lp.modSourceAtt = std::make_unique<ComboAtt>(processor.apvts, prefix + "ModSource", lp.modSourceBox);
        lp.syncDivAtt   = std::make_unique<ComboAtt>(processor.apvts, prefix + "SyncDiv", lp.syncDivBox);
        lp.syncAtt      = std::make_unique<ButtonAtt>(processor.apvts, prefix + "Sync", lp.syncToggle);
    }

    rootAtt  = std::make_unique<ComboAtt>(processor.apvts, "qtzRoot", rootBox);
    scaleAtt = std::make_unique<ComboAtt>(processor.apvts, "qtzScale", scaleBox);
    octMinAtt = std::make_unique<SliderAtt>(processor.apvts, "qtzOctMin", octMinSlider);
    octMaxAtt = std::make_unique<SliderAtt>(processor.apvts, "qtzOctMax", octMaxSlider);

    envAttackAtt  = std::make_unique<SliderAtt>(processor.apvts, "envAttack", envAttackKnob);
    envDecayAtt   = std::make_unique<SliderAtt>(processor.apvts, "envDecay", envDecayKnob);
    envSustainAtt = std::make_unique<SliderAtt>(processor.apvts, "envSustain", envSustainKnob);
    envReleaseAtt = std::make_unique<SliderAtt>(processor.apvts, "envRelease", envReleaseKnob);

    seqNumStepsAtt = std::make_unique<SliderAtt>(processor.apvts, "seqNumSteps", seqNumStepsSlider);
    seqClockDivAtt = std::make_unique<ComboAtt>(processor.apvts, "seqClockDiv", seqClockDivBox);
    shSourceAtt    = std::make_unique<ComboAtt>(processor.apvts, "shSource", shSourceBox);

    for (int i = 0; i < 16; ++i)
    {
        auto idx = juce::String(i + 1);
        stepVelAtts[i]  = std::make_unique<SliderAtt>(processor.apvts, "seqVel" + idx, stepVelSliders[i]);
        stepProbAtts[i] = std::make_unique<SliderAtt>(processor.apvts, "seqProb" + idx, stepProbSliders[i]);
        stepGateAtts[i] = std::make_unique<ButtonAtt>(processor.apvts, "seqGate" + idx, stepGateButtons[i]);
    }

    outChannelAtt    = std::make_unique<SliderAtt>(processor.apvts, "outChannel", outChannelSlider);
    outVelMinAtt     = std::make_unique<SliderAtt>(processor.apvts, "outVelMin", outVelMinSlider);
    outVelMaxAtt     = std::make_unique<SliderAtt>(processor.apvts, "outVelMax", outVelMaxSlider);
    outCCNumAtt      = std::make_unique<SliderAtt>(processor.apvts, "outCCNum", outCCNumSlider);
    outCCEnabledAtt  = std::make_unique<ButtonAtt>(processor.apvts, "outCCEnabled", outCCEnabledToggle);
}

void DetailView::destroyAttachments()
{
    for (int i = 0; i < 3; ++i)
    {
        auto& lp = lfoPanels[i];
        lp.rateAtt.reset(); lp.depthAtt.reset(); lp.modDepthAtt.reset();
        lp.waveformAtt.reset(); lp.modSourceAtt.reset(); lp.syncDivAtt.reset();
        lp.syncAtt.reset();
    }

    rootAtt.reset(); scaleAtt.reset();
    octMinAtt.reset(); octMaxAtt.reset();
    envAttackAtt.reset(); envDecayAtt.reset(); envSustainAtt.reset(); envReleaseAtt.reset();
    seqNumStepsAtt.reset(); seqClockDivAtt.reset(); shSourceAtt.reset();

    for (int i = 0; i < 16; ++i)
    {
        stepVelAtts[i].reset();
        stepProbAtts[i].reset();
        stepGateAtts[i].reset();
    }

    outChannelAtt.reset(); outVelMinAtt.reset(); outVelMaxAtt.reset();
    outCCNumAtt.reset(); outCCEnabledAtt.reset();
}

void DetailView::updateFromProcessor()
{
    int step = processor.currentStepAtomic.load();
    int numSteps = static_cast<int>(processor.apvts.getRawParameterValue("seqNumSteps")->load());
    dotGrid.setCurrentStep(step);
    dotGrid.setNumSteps(numSteps);
    dotGrid.repaint();
}

void DetailView::paint(juce::Graphics& g)
{
    g.fillAll(kBg);

    // Section backgrounds
    auto area = getLocalBounds().reduced(6);
    auto topRow = area.removeFromTop(250);
    int lfoW = (topRow.getWidth() - 180) / 3;

    for (int i = 0; i < 3; ++i)
        drawSectionBox(g, topRow.removeFromLeft(lfoW).reduced(3), "LFO " + juce::String(i + 1));

    auto rightPanel = topRow;
    auto qtzArea = rightPanel.removeFromTop(130).reduced(3);
    drawSectionBox(g, qtzArea, "QUANTIZER");
    drawSectionBox(g, rightPanel.reduced(3), "ENVELOPE");

    auto bottomArea = area;
    auto seqArea = bottomArea.removeFromLeft(bottomArea.getWidth() - 140).reduced(3);
    drawSectionBox(g, seqArea, "STEP SEQUENCER");
    drawSectionBox(g, bottomArea.reduced(3), "OUTPUT");
}

void DetailView::resized()
{
    auto area = getLocalBounds().reduced(6);
    auto topRow = area.removeFromTop(250);

    int lfoW = (topRow.getWidth() - 180) / 3;

    // --- LFO Panels ---
    for (int i = 0; i < 3; ++i)
    {
        auto& lp = lfoPanels[i];
        auto panelArea = topRow.removeFromLeft(lfoW).reduced(6);
        panelArea.removeFromTop(18); // title

        auto row1 = panelArea.removeFromTop(26);
        lp.waveformBox.setBounds(row1.removeFromLeft(row1.getWidth() / 2).reduced(2));
        lp.syncToggle.setBounds(row1.removeFromLeft(50));
        lp.syncDivBox.setBounds(row1.reduced(2));

        panelArea.removeFromTop(4);
        auto knobRow = panelArea.removeFromTop(90);
        int kw = knobRow.getWidth() / 3;
        auto placeKnob = [](juce::Slider& s, juce::Label& l, juce::Rectangle<int> b) {
            l.setBounds(b.removeFromTop(14));
            s.setBounds(b);
        };
        placeKnob(lp.rateKnob, lp.rateLabel, knobRow.removeFromLeft(kw));
        placeKnob(lp.depthKnob, lp.depthLabel, knobRow.removeFromLeft(kw));
        placeKnob(lp.modDepthKnob, lp.modDepthLabel, knobRow);

        panelArea.removeFromTop(4);
        auto modRow = panelArea.removeFromTop(26);
        lp.modSourceBox.setBounds(modRow.reduced(2));
    }

    // --- Right panel: Quantizer + Envelope ---
    auto rightPanel = topRow.reduced(6);
    {
        auto qtzArea = rightPanel.removeFromTop(124);
        qtzArea.removeFromTop(18); // title

        auto row1 = qtzArea.removeFromTop(26);
        rootLabel.setBounds(row1.removeFromLeft(30));
        rootBox.setBounds(row1.removeFromLeft(60).reduced(2));
        scaleLabel.setBounds(row1.removeFromLeft(34));
        scaleBox.setBounds(row1.reduced(2));

        qtzArea.removeFromTop(4);
        auto octRow = qtzArea.removeFromTop(70);
        int hw = octRow.getWidth() / 2;
        auto placeKnob = [](juce::Slider& s, juce::Label& l, juce::Rectangle<int> b) {
            l.setBounds(b.removeFromTop(14));
            s.setBounds(b);
        };
        placeKnob(octMinSlider, octMinLabel, octRow.removeFromLeft(hw));
        placeKnob(octMaxSlider, octMaxLabel, octRow);
    }
    {
        rightPanel.removeFromTop(6);
        auto envArea = rightPanel;
        envArea.removeFromTop(18); // title

        auto knobRow = envArea.removeFromTop(80);
        int kw = knobRow.getWidth() / 4;
        auto placeKnob = [](juce::Slider& s, juce::Label& l, juce::Rectangle<int> b) {
            l.setBounds(b.removeFromTop(14));
            s.setBounds(b);
        };
        placeKnob(envAttackKnob, envAttackLabel, knobRow.removeFromLeft(kw));
        placeKnob(envDecayKnob, envDecayLabel, knobRow.removeFromLeft(kw));
        placeKnob(envSustainKnob, envSustainLabel, knobRow.removeFromLeft(kw));
        placeKnob(envReleaseKnob, envReleaseLabel, knobRow);
    }

    // --- Bottom: Sequencer + Output ---
    auto bottomArea = area;
    auto seqArea = bottomArea.removeFromLeft(bottomArea.getWidth() - 140).reduced(6);
    seqArea.removeFromTop(18); // title

    // Controls row
    auto ctrlRow = seqArea.removeFromTop(26);
    seqNumStepsLabel.setBounds(ctrlRow.removeFromLeft(35));
    seqNumStepsSlider.setBounds(ctrlRow.removeFromLeft(80).reduced(2));
    seqClockDivLabel.setBounds(ctrlRow.removeFromLeft(35));
    seqClockDivBox.setBounds(ctrlRow.removeFromLeft(70).reduced(2));
    shSourceLabel.setBounds(ctrlRow.removeFromLeft(45));
    shSourceBox.setBounds(ctrlRow.removeFromLeft(70).reduced(2));

    seqArea.removeFromTop(8);

    // Dot grid
    dotGrid.setBounds(seqArea.removeFromTop(50));
    seqArea.removeFromTop(4);

    // Per-step velocity and probability (small knobs in a row)
    auto velRow = seqArea.removeFromTop(30);
    auto probRow = seqArea.removeFromTop(30);
    int stepW = velRow.getWidth() / 16;
    for (int i = 0; i < 16; ++i)
    {
        stepVelSliders[i].setBounds(velRow.removeFromLeft(stepW).reduced(1));
        stepProbSliders[i].setBounds(probRow.removeFromLeft(stepW).reduced(1));
    }

    // --- Output panel ---
    auto outArea = bottomArea.reduced(6);
    outArea.removeFromTop(18); // title
    auto placeKnob = [](juce::Slider& s, juce::Label& l, juce::Rectangle<int> b) {
        l.setBounds(b.removeFromTop(14));
        s.setBounds(b);
    };

    placeKnob(outChannelSlider, outChannelLabel, outArea.removeFromTop(40));
    outArea.removeFromTop(4);
    placeKnob(outVelMinSlider, outVelMinLabel, outArea.removeFromTop(56));
    outArea.removeFromTop(4);
    placeKnob(outVelMaxSlider, outVelMaxLabel, outArea.removeFromTop(56));
    outArea.removeFromTop(4);
    placeKnob(outCCNumSlider, outCCNumLabel, outArea.removeFromTop(40));
    outArea.removeFromTop(4);
    outCCEnabledToggle.setBounds(outArea.removeFromTop(24));
}
