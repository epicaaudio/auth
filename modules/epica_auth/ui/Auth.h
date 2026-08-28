/*
  ==============================================================================

  Shared Epica auth screen. Fixed 356x494 canvas, identical across all plugins.
  License submission is delegated to EpicaLib::submitAuth (auth/AuthClient.h).

  ==============================================================================
*/

#pragma once

#include <functional>
#include <juce_gui_basics/juce_gui_basics.h>
#include "ValidatingOverlay.h"
#include "Error.h"

//==============================================================================
class Auth  : public juce::Component,
              public juce::Button::Listener,
              private juce::Timer
{
public:
    //==============================================================================
    Auth (std::function<void()> openPlugin);
    ~Auth() override;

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
    std::unique_ptr<juce::Label> juce__pass_error;
    std::unique_ptr<juce::TextEditor> juce__textLicense;
    std::unique_ptr<juce::TextEditor> juce__textEmail;
    std::unique_ptr<juce::Label> juce__label;
    std::unique_ptr<juce::Label> juce__label2;
    std::unique_ptr<juce::Label> juce__textEmailError;
    std::unique_ptr<juce::Label> juce__textLicenseError;
    std::unique_ptr<juce::Label> juce__submitInfoText;
    std::unique_ptr<juce::ImageButton> juce__textLicenseSubmit;
    std::unique_ptr<juce::Drawable> drawable1;

    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Auth)
};
