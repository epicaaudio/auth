#pragma once

#include <cmath>
#include <juce_gui_basics/juce_gui_basics.h>

// A real child Component so it paints after (on top of) sibling components added
// before it — drawing this overlay from the parent's paint() would always land
// underneath the children, since JUCE paints child components after the parent.
//
// Geometry is fixed to the shared 534x741 auth-screen canvas.
class ValidatingOverlay : public juce::Component
{
public:
    void paint (juce::Graphics& g) override
    {
        g.setColour (juce::Colours::black.withAlpha (0.42f));
        g.fillRect (getLocalBounds());

        juce::Rectangle<float> pill (79.5f, 312.0f, 375.0f, 99.0f);
        g.setColour (juce::Colour (0xfff9eee5));
        g.fillRoundedRectangle (pill, 21.0f);

        const float dotAlpha = 0.4f + 0.6f * (0.5f + 0.5f * std::sin (pulse));
        g.setColour (juce::Colour (0xff7ba3db).withAlpha (dotAlpha));
        g.fillEllipse (pill.getX() + 51.0f, pill.getY() + 31.5f, 12.0f, 12.0f);

        g.setColour (juce::Colour (0xff5a82bc));
        g.setFont (juce::Font (16.5f, juce::Font::bold));
        g.drawText ("VALIDATING...", juce::Rectangle<float> (pill.getX() + 75.0f, pill.getY() + 24.0f, 255.0f, 27.0f),
                    juce::Justification::centredLeft);

        juce::Rectangle<float> track (pill.getCentreX() - 127.5f, pill.getBottom() - 33.0f, 255.0f, 6.0f);
        g.setColour (juce::Colour (0xffe5dcd3));
        g.fillRoundedRectangle (track, 3.0f);

        const float fillWidth = track.getWidth() * (0.25f + 0.5f * (0.5f + 0.5f * std::sin (pulse * 0.6f)));
        g.setColour (juce::Colour (0xff7ba3db));
        g.fillRoundedRectangle (track.withWidth (fillWidth), 3.0f);
    }

    float pulse = 0.0f;
};
