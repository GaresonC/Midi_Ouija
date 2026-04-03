#include "PluginEditor.h"

//==============================================================================
// Custom LookAndFeel — arc-style rotary knobs
//==============================================================================
void MidiOuijaLookAndFeel::drawRotarySlider(juce::Graphics& g,
                                             int x, int y, int width, int height,
                                             float sliderPos,
                                             float startAngle, float endAngle,
                                             juce::Slider& slider)
{
    auto bounds = juce::Rectangle<int>(x, y, width, height).toFloat().reduced(4.0f);
    auto radius = juce::jmin(bounds.getWidth(), bounds.getHeight()) * 0.5f;
    auto centre = bounds.getCentre();
    auto arcRadius = radius - 4.0f;
    auto lineW = 3.0f;

    // Background arc (full range)
    juce::Path bgArc;
    bgArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                         startAngle, endAngle, true);
    g.setColour(juce::Colour(0xff333333));
    g.strokePath(bgArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved,
                                              juce::PathStrokeType::rounded));

    // Value arc
    auto toAngle = startAngle + sliderPos * (endAngle - startAngle);
    juce::Path valueArc;
    valueArc.addCentredArc(centre.x, centre.y, arcRadius, arcRadius, 0.0f,
                            startAngle, toAngle, true);

    auto fillColour = slider.findColour(juce::Slider::rotarySliderFillColourId);
    if (fillColour.isTransparent())
        fillColour = juce::Colour(0xffff6600);
    g.setColour(fillColour);
    g.strokePath(valueArc, juce::PathStrokeType(lineW, juce::PathStrokeType::curved,
                                                 juce::PathStrokeType::rounded));

    // Knob body
    auto knobRadius = arcRadius - 6.0f;
    g.setColour(juce::Colour(0xff222222));
    g.fillEllipse(centre.x - knobRadius, centre.y - knobRadius,
                  knobRadius * 2.0f, knobRadius * 2.0f);

    // Subtle rim
    g.setColour(juce::Colour(0xff3a3a3a));
    g.drawEllipse(centre.x - knobRadius, centre.y - knobRadius,
                  knobRadius * 2.0f, knobRadius * 2.0f, 1.0f);

    // Indicator line
    auto indicatorLen = knobRadius * 0.7f;
    juce::Point<float> tip(centre.x + indicatorLen * std::sin(toAngle),
                           centre.y - indicatorLen * std::cos(toAngle));
    g.setColour(fillColour);
    g.drawLine(centre.x, centre.y, tip.x, tip.y, 2.0f);
}

//==============================================================================
// Editor
//==============================================================================
MidiOuijaEditor::MidiOuijaEditor(MidiOuijaProcessor& p)
    : AudioProcessorEditor(&p), processor(p), detailView(p), simpleView(p)
{
    setLookAndFeel(&lookAndFeel);
    setSize(900, 600);

    addAndMakeVisible(detailView);
    addAndMakeVisible(simpleView);
    addAndMakeVisible(viewToggleBtn);

    viewToggleBtn.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff333333));
    viewToggleBtn.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffe0e0e0));

    viewToggleBtn.onClick = [this]() {
        bool goSimple = detailView.isVisible();
        switchView(goSimple);
    };

    // Start in the saved view mode
    bool startSimple = processor.simpleViewMode.load();
    switchView(startSimple);

    startTimerHz(30);
}

MidiOuijaEditor::~MidiOuijaEditor()
{
    setLookAndFeel(nullptr);
}

void MidiOuijaEditor::switchView(bool simple)
{
    if (simple)
    {
        detailView.destroyAttachments();
        detailView.setVisible(false);

        simpleView.setVisible(true);
        simpleView.createAttachments();

        viewToggleBtn.setButtonText("Detail");
    }
    else
    {
        simpleView.destroyAttachments();
        simpleView.setVisible(false);

        detailView.setVisible(true);
        detailView.createAttachments();

        viewToggleBtn.setButtonText("Simple");
    }

    processor.simpleViewMode.store(simple);
}

void MidiOuijaEditor::paint(juce::Graphics& g)
{
    g.fillAll(juce::Colour(0xff141414));
}

void MidiOuijaEditor::resized()
{
    auto area = getLocalBounds();

    // View toggle button in top-right
    viewToggleBtn.setBounds(area.getWidth() - 80, 6, 70, 24);

    // Both views fill the entire area
    detailView.setBounds(area);
    simpleView.setBounds(area);
}

void MidiOuijaEditor::timerCallback()
{
    if (detailView.isVisible())
        detailView.updateFromProcessor();
    else
        simpleView.updateFromProcessor();
}
