#include "StepDotGrid.h"

StepDotGrid::StepDotGrid(MidiOuijaProcessor& p) : processor(p) {}
StepDotGrid::~StepDotGrid() {}

juce::Rectangle<float> StepDotGrid::getDotBounds(int step) const
{
    float w = static_cast<float>(getWidth());
    float h = static_cast<float>(getHeight());
    float dotSize = juce::jmin(h * 0.6f, w / 16.0f * 0.7f);
    float spacing = w / 16.0f;
    float x = spacing * step + (spacing - dotSize) * 0.5f;
    float y = (h - dotSize) * 0.5f;
    return { x, y, dotSize, dotSize };
}

void StepDotGrid::paint(juce::Graphics& g)
{
    for (int i = 0; i < 16; ++i)
    {
        auto bounds = getDotBounds(i);
        bool isActive = (i == currentStep);
        bool isEnabled = (i < numSteps);
        bool gateOn = processor.apvts.getRawParameterValue("seqGate" + juce::String(i + 1))->load() >= 0.5f;

        if (!isEnabled)
        {
            // Steps beyond numSteps: very dim
            g.setColour(juce::Colour(0xff1a1a1a));
            g.fillEllipse(bounds);
            continue;
        }

        if (isActive)
        {
            // Active step: orange glow
            g.setColour(juce::Colour(0xffff6600).withAlpha(0.3f));
            g.fillEllipse(bounds.expanded(4.0f));
            g.setColour(juce::Colour(0xffff6600));
        }
        else if (gateOn)
        {
            // Enabled: bright
            g.setColour(juce::Colour(0xffe0e0e0));
        }
        else
        {
            // Disabled: dim
            g.setColour(juce::Colour(0xff333333));
        }

        g.fillEllipse(bounds);

        // Step number label
        g.setColour(isActive ? juce::Colour(0xffffffff) : juce::Colour(0xff666666));
        g.setFont(9.0f);
        g.drawText(juce::String(i + 1), bounds.toNearestInt().withY(bounds.toNearestInt().getBottom() + 2).withHeight(12),
                   juce::Justification::centred, false);
    }
}

void StepDotGrid::mouseDown(const juce::MouseEvent& e)
{
    for (int i = 0; i < numSteps; ++i)
    {
        if (getDotBounds(i).expanded(4.0f).contains(e.position))
        {
            auto paramId = "seqGate" + juce::String(i + 1);
            auto* param = processor.apvts.getParameter(paramId);
            if (param != nullptr)
            {
                bool current = param->getValue() >= 0.5f;
                param->setValueNotifyingHost(current ? 0.0f : 1.0f);
            }
            repaint();
            return;
        }
    }
}
