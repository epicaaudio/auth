/*
  ==============================================================================

  Shared Epica auth screen. Fixed 534x741 canvas, identical across all plugins.

  ==============================================================================
*/

#include <regex>

#include <EpicaAuthData.h>
#include "Auth.h"
#include "AuthCanvas.h"
#include "Fonts.h"
#include "../epicalib/Logger.h"
#include "../auth/AuthClient.h"

//==============================================================================
Auth::Auth (std::function<void()> openPlugin)
    : success(openPlugin)
{
    juce__pass_error.reset (new juce::Label ("pass error", juce::String()));
    addAndMakeVisible (juce__pass_error.get());
    juce__pass_error->setFont (EpicaLib::Fonts::mulish (22.50f));
    juce__pass_error->setJustificationType (juce::Justification::centred);
    juce__pass_error->setEditable (false, false, false);
    juce__pass_error->setColour (juce::Label::textColourId, juce::Colours::red);
    juce__pass_error->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__pass_error->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__pass_error->setBounds (309, 311, 276, 54);

    juce__textLicense.reset (new juce::TextEditor ("LicenseTextBox"));
    addAndMakeVisible (juce__textLicense.get());
    juce__textLicense->setMultiLine (true);
    juce__textLicense->setReturnKeyStartsNewLine (true);
    juce__textLicense->setReadOnly (false);
    juce__textLicense->setScrollbarsShown (true);
    juce__textLicense->setCaretVisible (true);
    juce__textLicense->setPopupMenuEnabled (true);
    juce__textLicense->setColour (juce::TextEditor::textColourId, juce::Colour (0xff252525));
    juce__textLicense->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x50495358));
    juce__textLicense->setText (juce::String());
    juce__textLicense->setBounds (42, 315, 450, 192);

    juce__textEmail.reset (new juce::TextEditor ("TextEmail"));
    addAndMakeVisible (juce__textEmail.get());
    juce__textEmail->setMultiLine (false);
    juce__textEmail->setReturnKeyStartsNewLine (false);
    juce__textEmail->setReadOnly (false);
    juce__textEmail->setScrollbarsShown (true);
    juce__textEmail->setCaretVisible (true);
    juce__textEmail->setPopupMenuEnabled (true);
    juce__textEmail->setColour (juce::TextEditor::textColourId, juce::Colour (0xff252525));
    juce__textEmail->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x50495358));
    juce__textEmail->setText (juce::String());
    juce__textEmail->setBounds (42, 201, 450, 51);

    juce__label.reset (new juce::Label ("new label", TRANS("License key")));
    addAndMakeVisible (juce__label.get());
    juce__label->setFont (EpicaLib::Fonts::aldrich (16.50f));
    juce__label->setJustificationType (juce::Justification::centredLeft);
    juce__label->setEditable (false, false, false);
    juce__label->setColour (juce::Label::textColourId, juce::Colour (0xff3182b5));
    juce__label->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__label->setBounds (42, 288, 225, 24);

    juce__label2.reset (new juce::Label ("new label", TRANS("Email")));
    addAndMakeVisible (juce__label2.get());
    juce__label2->setFont (EpicaLib::Fonts::aldrich (16.50f));
    juce__label2->setJustificationType (juce::Justification::centredLeft);
    juce__label2->setEditable (false, false, false);
    juce__label2->setColour (juce::Label::textColourId, juce::Colour (0xff3182b5));
    juce__label2->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label2->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__label2->setBounds (42, 174, 225, 24);

    juce__textEmailError.reset (new juce::Label ("TextEmailError", juce::String()));
    addAndMakeVisible (juce__textEmailError.get());
    juce__textEmailError->setFont (EpicaLib::Fonts::mulish (21.00f));
    juce__textEmailError->setJustificationType (juce::Justification::centredRight);
    juce__textEmailError->setEditable (false, false, false);
    juce__textEmailError->setColour (juce::Label::textColourId, juce::Colour (0x90eb1818));
    juce__textEmailError->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__textEmailError->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__textEmailError->setBounds (42, 258, 450, 21);

    juce__textLicenseError.reset (new juce::Label ("TextLicenseError", juce::String()));
    addAndMakeVisible (juce__textLicenseError.get());
    juce__textLicenseError->setFont (EpicaLib::Fonts::mulish (21.00f));
    juce__textLicenseError->setJustificationType (juce::Justification::centred);
    juce__textLicenseError->setEditable (false, false, false);
    juce__textLicenseError->setColour (juce::Label::textColourId, juce::Colour (0x90f50000));
    juce__textLicenseError->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__textLicenseError->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__textLicenseError->setBounds (42, 516, 450, 21);

    juce__submitInfoText.reset (new juce::Label ("SubmitInfoText", juce::String()));
    addAndMakeVisible (juce__submitInfoText.get());
    juce__submitInfoText->setFont (EpicaLib::Fonts::mulish (19.50f));
    juce__submitInfoText->setJustificationType (juce::Justification::centredRight);
    juce__submitInfoText->setEditable (false, false, false);
    juce__submitInfoText->setColour (juce::Label::textColourId, juce::Colour (0xc074e2fd));
    juce__submitInfoText->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__submitInfoText->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__submitInfoText->setBounds (42, 630, 450, 23);

    juce__textLicenseSubmit.reset (new juce::ImageButton ("new button"));
    addAndMakeVisible (juce__textLicenseSubmit.get());
    juce__textLicenseSubmit->setButtonText (juce::String());
    juce__textLicenseSubmit->addListener (this);
    juce__textLicenseSubmit->setMouseCursor (juce::MouseCursor::PointingHandCursor);
    juce__textLicenseSubmit->setImages (false, true, true,
                                        juce::ImageCache::getFromMemory (EpicaAuthData::button_auth_up_png, EpicaAuthData::button_auth_up_pngSize), 1.000f, juce::Colour (0x00000000),
                                        juce::Image(), 1.000f, juce::Colour (0x00000000),
                                        juce::ImageCache::getFromMemory (EpicaAuthData::button_auth_down_png, EpicaAuthData::button_auth_down_pngSize), 1.000f, juce::Colour (0x00000000));
    juce__textLicenseSubmit->setBounds (42, 549, 450, 69);

    drawable1 = juce::Drawable::createFromImageData (EpicaAuthData::skin_auth_png, EpicaAuthData::skin_auth_pngSize);

    addChildComponent (validatingOverlay);

    setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
}

Auth::~Auth()
{
    juce__pass_error = nullptr;
    juce__textLicense = nullptr;
    juce__textEmail = nullptr;
    juce__label = nullptr;
    juce__label2 = nullptr;
    juce__textEmailError = nullptr;
    juce__textLicenseError = nullptr;
    juce__submitInfoText = nullptr;
    juce__textLicenseSubmit = nullptr;
    drawable1 = nullptr;
}

//==============================================================================
void Auth::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff0a1016));

    {
        int x = 0, y = 0, width = epica_auth::kAuthWidth, height = epica_auth::kAuthHeight;
        g.setColour (juce::Colours::black);
        jassert (drawable1 != nullptr);
        if (drawable1 != nullptr)
            drawable1->drawWithin (g, juce::Rectangle<int> (x, y, width, height).toFloat(),
                                   juce::RectanglePlacement::stretchToFit, 1.000f);
    }
}

void Auth::resized()
{
    validatingOverlay.setBounds (getLocalBounds());
}

void Auth::buttonClicked (juce::Button* buttonThatWasClicked)
{
    if (buttonThatWasClicked != juce__textLicenseSubmit.get())
        return;

    if (isValidating) return;

    juce__textEmailError->setText("", juce::NotificationType::dontSendNotification);
    juce__textLicenseError->setText("", juce::NotificationType::dontSendNotification);

    EpicaLib::Logger::info("submitting authorization");
    juce::String email = juce__textEmail->getText()
        .replace(juce::String("\n"), juce::String(""))
        .trim();

    EpicaLib::Logger::debug("email: " + email.toStdString());

    if (email.length() == 0) {
        EpicaLib::Logger::warning("Attempt to submit without email...");
        juce__textEmailError->setText(
            "Error: Please enter an email.", juce::NotificationType::dontSendNotification);
        return;
    }

    std::regex pattern("^[^@]+@[^@]+\\.[^@]+$");

    if (!std::regex_match(email.toStdString(), pattern)) {
        EpicaLib::Logger::warning("Attempt to submit an invalid email...");
        juce__textEmailError->setText(
            "Error: invalid email", juce::NotificationType::dontSendNotification);
        return;
    }

    juce::String license = juce__textLicense->getText()
        .replace(juce::String("\n"), juce::String(""))
        .trim();

    EpicaLib::Logger::debug("license: " + license.toStdString());

    if (license.length() == 0) {
        EpicaLib::Logger::warning("Attempt to submit without a license key...");
        juce__textLicenseError->setText(
            "Error: Please enter your license key", juce::NotificationType::dontSendNotification);
        return;
    }

    juce::Component::SafePointer<Auth> safeThis (this);

    EpicaLib::submitAuth (this, EpicaLib::LicenseKind::Standard, email, license,
        [safeThis] (bool validating) {
            if (safeThis != nullptr) safeThis->setValidating (validating);
        },
        [safeThis] (EpicaLib::AuthOutcome outcome) {
            if (safeThis == nullptr) return;

            switch (outcome.status)
            {
                case EpicaLib::AuthOutcome::Status::Success:
                    safeThis->juce__submitInfoText->setText("", juce::NotificationType::dontSendNotification);
                    safeThis->success();
                    break;

                case EpicaLib::AuthOutcome::Status::TokenMismatch:
                    safeThis->juce__submitInfoText->setText("", juce::NotificationType::dontSendNotification);
                    safeThis->juce__textLicenseError->setText(
                        "Authentication failed, please contact support@epicaaudio.com",
                        juce::NotificationType::dontSendNotification);
                    break;

                case EpicaLib::AuthOutcome::Status::HttpError:
                    safeThis->juce__submitInfoText->setText("", juce::NotificationType::dontSendNotification);
                    safeThis->juce__textLicenseError->setText(
                        outcome.serverBody, juce::NotificationType::dontSendNotification);
                    break;

                case EpicaLib::AuthOutcome::Status::NetworkError:
                    safeThis->addAndMakeVisible(safeThis->_error);
                    break;
            }
        });
}

//==============================================================================
void Auth::setValidating (bool shouldValidate)
{
    isValidating = shouldValidate;

    juce__textEmail->setEnabled(!shouldValidate);
    juce__textLicense->setEnabled(!shouldValidate);
    juce__textLicenseSubmit->setEnabled(!shouldValidate);

    validatingOverlay.setVisible(shouldValidate);

    if (shouldValidate) {
        validatingOverlay.toFront(false);
        validatingOverlay.pulse = 0.0f;
        startTimerHz(30);
    } else {
        stopTimer();
    }

    repaint();
}

void Auth::timerCallback()
{
    validatingOverlay.pulse += 0.12f;
    validatingOverlay.repaint();
}
