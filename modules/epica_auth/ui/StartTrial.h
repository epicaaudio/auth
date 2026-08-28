/*
  ==============================================================================

  Shared Epica auth screen. Fixed 356x494 canvas, identical across all plugins.

  ==============================================================================
*/

#pragma once

#include <functional>
#include <juce_gui_basics/juce_gui_basics.h>
#include "ValidatingOverlay.h"

//==============================================================================
class StartTrial  : public juce::Component,
                    public juce::Button::Listener,
                    private juce::Timer
{
public:
    //==============================================================================
    StartTrial (std::function<void()> openPlugin, std::function<void()> trialExpired);
    ~StartTrial() override;

    //==============================================================================
    void paint (juce::Graphics& g) override;
    void resized() override;
    void buttonClicked (juce::Button* buttonThatWasClicked) override;

private:
    //==============================================================================
    std::function<void()> handleStartButtonClick;
    std::function<void()> handleTrialExpired;

    void beginTrialRequest();
    void setValidating (bool shouldValidate);
    void timerCallback() override;

    bool isValidating = false;
    ValidatingOverlay validatingOverlay;

    //==============================================================================
    std::unique_ptr<juce::ImageButton> juce__StartTrialButton;
    std::unique_ptr<juce::Drawable> drawable1;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (StartTrial)
};
