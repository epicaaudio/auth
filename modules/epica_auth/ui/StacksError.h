/*
  ==============================================================================

  Shared Epica auth screen. Fixed 534x741 canvas, identical across all plugins.

  ==============================================================================
*/

#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

//==============================================================================
class StacksError  : public juce::Component
{
public:
    //==============================================================================
    StacksError ();
    ~StacksError() override;

    //==============================================================================
    /** Sets the user-facing error copy (mapped by Root from the STACKS auth result). */
    void setStacksErrorMessage (const juce::String& messageFromAuthenticationComplete);

    void paint (juce::Graphics& g) override;
    void resized() override;

private:
    //==============================================================================
    std::unique_ptr<juce::Label> juce__error_description;
    std::unique_ptr<juce::Label> juce__label3;
    std::unique_ptr<juce::Drawable> drawable1;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StacksError)
};
