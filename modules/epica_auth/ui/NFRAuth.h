/*
  ==============================================================================

  Shared Epica auth screen. Fixed 356x494 canvas, identical across all plugins.
  NFR license submission is delegated to EpicaLib::submitAuth (auth/AuthClient.h).

  ==============================================================================
*/

#pragma once

#include <functional>
#include <juce_gui_basics/juce_gui_basics.h>
#include "ValidatingOverlay.h"
#include "Error.h"

//==============================================================================
class NFRAuth  : public juce::Component,
                 public juce::Button::Listener,
                 private juce::Timer
{
public:
    //==============================================================================
    NFRAuth (std::function<void()> openPlugin);
    ~NFRAuth() override;

    //==============================================================================
    void paint (juce::Graphics& g) override;
    void resized() override;
    void buttonClicked (juce::Button* buttonThatWasClicked) override;

private:
    //==============================================================================
    std::function<void()> success;
    Error _error;

    void setValidating (bool shouldValidate);
    void timerCallback() override;

    bool isValidating = false;
    ValidatingOverlay validatingOverlay;

    //==============================================================================
    std::unique_ptr<juce::TextEditor> juce__emailNFRInput;
    std::unique_ptr<juce::Label> juce__emailLabel;
    std::unique_ptr<juce::Label> juce__errorNFR;
    std::unique_ptr<juce::ImageButton> juce__textLicenseSubmit;
    std::unique_ptr<juce::Drawable> drawable1;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (NFRAuth)
};
