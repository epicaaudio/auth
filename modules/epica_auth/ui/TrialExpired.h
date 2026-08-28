/*
  ==============================================================================

  Shared Epica auth screen. Fixed 356x494 canvas, identical across all plugins.

  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

//==============================================================================
class TrialExpired  : public juce::Component,
                      public juce::Button::Listener
{
public:
    //==============================================================================
    TrialExpired ();
    ~TrialExpired() override;

    //==============================================================================
    void paint (juce::Graphics& g) override;
    void resized() override;
    void buttonClicked (juce::Button* buttonThatWasClicked) override;

private:
    //==============================================================================
    std::unique_ptr<juce::ImageButton> juce__buyNowButton;
    std::unique_ptr<juce::Label> juce__label;
    std::unique_ptr<juce::Drawable> drawable1;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrialExpired)
};
