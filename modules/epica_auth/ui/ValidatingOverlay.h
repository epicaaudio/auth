#pragma once

#include <cmath>
#include <juce_gui_basics/juce_gui_basics.h>

// A real child Component so it paints after (on top of) sibling components added
// before it — drawing this overlay from the parent's paint() would always land
// underneath the children, since JUCE paints child components after the parent.
//
// Geometry is fixed to the shared 356x494 auth-screen canvas.
class ValidatingOverlay : public juce::Component
{
public:
    void paint (juce::Graphics& g) override
    {
        g.setColour (juce::Colours::black.withAlpha (0.42f));
        g.fillRect (getLocalBounds());

        juce::Rectangle<float> pill (53.0f, 208.0f, 250.0f, 66.0f);
        g.setColour (juce::Colour (0xfff9eee5));
        g.fillRoundedRectangle (pill, 14.0f);

        const float dotAlpha = 0.4f + 0.6f * (0.5f + 0.5f * std::sin (pulse));
        g.setColour (juce::Colour (0xff7ba3db).withAlpha (dotAlpha));
        g.fillEllipse (pill.getX() + 34.0f, pill.getY() + 21.0f, 8.0f, 8.0f);

        g.setColour (juce::Colour (0xff5a82bc));
        g.setFont (juce::Font (11.0f, juce::Font::bold));
        g.drawText ("VALIDATING...", juce::Rectangle<float> (pill.getX() + 50.0f, pill.getY() + 16.0f, 170.0f, 18.0f),
                    juce::Justification::centredLeft);

        juce::Rectangle<float> track (pill.getCentreX() - 85.0f, pill.getBottom() - 22.0f, 170.0f, 4.0f);
        g.setColour (juce::Colour (0xffe5dcd3));
        g.fillRoundedRectangle (track, 2.0f);

        const float fillWidth = track.getWidth() * (0.25f + 0.5f * (0.5f + 0.5f * std::sin (pulse * 0.6f)));
        g.setColour (juce::Colour (0xff7ba3db));
        g.fillRoundedRectangle (track.withWidth (fillWidth), 2.0f);
    }

    float pulse = 0.0f;
};
