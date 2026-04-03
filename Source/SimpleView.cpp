#include "SimpleView.h"

SimpleView::SimpleView(MidiOuijaProcessor& p)
    : processor(p), dotGrid(p)
{
    setupKnob(lfo1RateKnob, lfo1RateLabel, "LFO 1");
    setupKnob(lfo2RateKnob, lfo2RateLabel, "LFO 2");
    setupKnob(lfo3RateKnob, lfo3RateLabel, "LFO 3");

    scaleInfoLabel.setJustificationType(juce::Justification::centred);
    scaleInfoLabel.setColour(juce::Label::textColourId, juce::Colour(0xff888888));
    scaleInfoLabel.setFont(juce::Font(14.0f));
    addAndMakeVisible(scaleInfoLabel);

    addAndMakeVisible(dotGrid);
}

SimpleView::~SimpleView()
{
    destroyAttachments();
}

void SimpleView::setupKnob(juce::Slider& s, juce::Label& l, const juce::String& name)
{
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 80, 18);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffff6600));
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xffe0e0e0));
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(s);

    l.setText(name, juce::dontSendNotification);
    l.setJustificationType(juce::Justification::centred);
    l.setColour(juce::Label::textColourId, juce::Colour(0xffe0e0e0));
    l.setFont(juce::Font(13.0f));
    addAndMakeVisible(l);
}

void SimpleView::createAttachments()
{
    lfo1RateAtt = std::make_unique<SliderAtt>(processor.apvts, "lfo1Rate", lfo1RateKnob);
    lfo2RateAtt = std::make_unique<SliderAtt>(processor.apvts, "lfo2Rate", lfo2RateKnob);
    lfo3RateAtt = std::make_unique<SliderAtt>(processor.apvts, "lfo3Rate", lfo3RateKnob);
}

void SimpleView::destroyAttachments()
{
    lfo1RateAtt.reset();
    lfo2RateAtt.reset();
    lfo3RateAtt.reset();
}

void SimpleView::updateFromProcessor()
{
    int step = processor.currentStepAtomic.load();
    int numSteps = static_cast<int>(processor.apvts.getRawParameterValue("seqNumSteps")->load());
    dotGrid.setCurrentStep(step);
    dotGrid.setNumSteps(numSteps);
    dotGrid.repaint();

    // Update scale info label
    static const juce::StringArray noteNames { "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B" };
    int root = static_cast<int>(processor.apvts.getRawParameterValue("qtzRoot")->load());
    int scaleIdx = static_cast<int>(processor.apvts.getRawParameterValue("qtzScale")->load());
    auto scaleNames = Quantizer::getScaleNames();
    juce::String info = noteNames[juce::jlimit(0, 11, root)] + " " +
                        scaleNames[juce::jlimit(0, scaleNames.size() - 1, scaleIdx)];
    scaleInfoLabel.setText(info, juce::dontSendNotification);
}

void SimpleView::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff141414));

    // Title
    g.setColour(juce::Colour(0xffff6600));
    g.setFont(juce::Font(24.0f, juce::Font::bold));
    g.drawText("MIDI OUIJA", getLocalBounds().removeFromTop(50), juce::Justification::centred);
}

void SimpleView::resized()
{
    auto area = getLocalBounds().reduced(20);
    area.removeFromTop(50); // title

    // Scale info
    scaleInfoLabel.setBounds(area.removeFromTop(24));
    area.removeFromTop(10);

    // 3 knobs centred
    auto knobArea = area.removeFromTop(180);
    int knobW = 120;
    int totalKnobW = knobW * 3 + 40;
    int startX = (knobArea.getWidth() - totalKnobW) / 2 + knobArea.getX();

    auto placeKnob = [&](juce::Slider& s, juce::Label& l, int x) {
        l.setBounds(x, knobArea.getY(), knobW, 20);
        s.setBounds(x, knobArea.getY() + 22, knobW, knobW);
    };

    placeKnob(lfo1RateKnob, lfo1RateLabel, startX);
    placeKnob(lfo2RateKnob, lfo2RateLabel, startX + knobW + 20);
    placeKnob(lfo3RateKnob, lfo3RateLabel, startX + (knobW + 20) * 2);

    area.removeFromTop(20);

    // Dot grid
    dotGrid.setBounds(area.removeFromTop(60));
}
