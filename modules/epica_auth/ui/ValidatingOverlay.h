#pragma once

#include <cmath>
#include <juce_gui_basics/juce_gui_basics.h>

// A real child Component so it paints after (on top of) sibling components added
// before it — drawing this overlay from the parent's paint() would always land
// underneath the children, since JUCE paints child components after the parent.
//
// Geometry is fixed to the shared 445x618 auth-screen canvas.
class ValidatingOverlay : public juce::Component
{
public:
    void paint (juce::Graphics& g) override
    {
        g.setColour (juce::Colours::black.withAlpha (0.42f));
        g.fillRect (getLocalBounds());

        juce::Rectangle<float> pill (66.25f, 260.0f, 312.5f, 82.5f);
        g.setColour (juce::Colour (0xfff9eee5));
        g.fillRoundedRectangle (pill, 17.5f);

        const float dotAlpha = 0.4f + 0.6f * (0.5f + 0.5f * std::sin (pulse));
        g.setColour (juce::Colour (0xff7ba3db).withAlpha (dotAlpha));
        g.fillEllipse (pill.getX() + 42.5f, pill.getY() + 26.25f, 10.0f, 10.0f);

        g.setColour (juce::Colour (0xff5a82bc));
        g.setFont (juce::Font (13.75f, juce::Font::bold));
        g.drawText ("VALIDATING...", juce::Rectangle<float> (pill.getX() + 62.5f, pill.getY() + 20.0f, 212.5f, 22.5f),
                    juce::Justification::centredLeft);

        juce::Rectangle<float> track (pill.getCentreX() - 106.25f, pill.getBottom() - 27.5f, 212.5f, 5.0f);
        g.setColour (juce::Colour (0xffe5dcd3));
        g.fillRoundedRectangle (track, 2.5f);

        const float fillWidth = track.getWidth() * (0.25f + 0.5f * (0.5f + 0.5f * std::sin (pulse * 0.6f)));
        g.setColour (juce::Colour (0xff7ba3db));
        g.fillRoundedRectangle (track.withWidth (fillWidth), 2.5f);
    }

    float pulse = 0.0f;
};
