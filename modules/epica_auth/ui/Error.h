/*
  ==============================================================================

  Shared Epica auth screen. Fixed 534x741 canvas, identical across all plugins.
  Ported from the Projucer-generated original; hand-maintained here.

  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

//==============================================================================
class Error  : public juce::Component,
               public juce::Button::Listener
{
public:
    //==============================================================================
    Error ();
    ~Error() override;

    //==============================================================================
    void paint (juce::Graphics& g) override;
    void resized() override;
    void buttonClicked (juce::Button* buttonThatWasClicked) override;

private:
    //==============================================================================
    std::unique_ptr<juce::Label> juce__label2;
    std::unique_ptr<juce::Label> juce__label3;
    std::unique_ptr<juce::ImageButton> juce__contactSupportButton;
    std::unique_ptr<juce::Drawable> drawable1;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Error)
};
