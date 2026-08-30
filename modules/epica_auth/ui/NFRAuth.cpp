/*
  ==============================================================================

  Shared Epica auth screen. Fixed 445x618 canvas, identical across all plugins.

  ==============================================================================
*/

#include <regex>

#include <EpicaAuthData.h>
#include "NFRAuth.h"
#include "AuthCanvas.h"
#include "Fonts.h"
#include "../epicalib/Logger.h"
#include "../auth/AuthClient.h"

//==============================================================================
NFRAuth::NFRAuth (std::function<void()> openPlugin)
    : success(openPlugin)
{
    juce__emailNFRInput.reset (new juce::TextEditor ("emailNFRInput"));
    addAndMakeVisible (juce__emailNFRInput.get());
    juce__emailNFRInput->setMultiLine (false);
    juce__emailNFRInput->setReturnKeyStartsNewLine (false);
    juce__emailNFRInput->setReadOnly (false);
    juce__emailNFRInput->setScrollbarsShown (true);
    juce__emailNFRInput->setCaretVisible (true);
    juce__emailNFRInput->setPopupMenuEnabled (true);
    juce__emailNFRInput->setColour (juce::TextEditor::textColourId, juce::Colour (0xff252525));
    juce__emailNFRInput->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x63495358));
    juce__emailNFRInput->setText (juce::String());
    juce__emailNFRInput->setBounds (35, 210, 375, 43);

    juce__emailLabel.reset (new juce::Label ("emailLabel", TRANS("email")));
    addAndMakeVisible (juce__emailLabel.get());
    juce__emailLabel->setFont (EpicaLib::Fonts::aldrich (13.75f));
    juce__emailLabel->setJustificationType (juce::Justification::centredLeft);
    juce__emailLabel->setEditable (false, false, false);
    juce__emailLabel->setColour (juce::Label::textColourId, juce::Colour (0xff3182b5));
    juce__emailLabel->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__emailLabel->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__emailLabel->setBounds (35, 188, 188, 20);

    juce__errorNFR.reset (new juce::Label ("errorNFR", juce::String()));
    addAndMakeVisible (juce__errorNFR.get());
    juce__errorNFR->setFont (EpicaLib::Fonts::mulish (16.25f));
    juce__errorNFR->setJustificationType (juce::Justification::centred);
    juce__errorNFR->setEditable (false, false, false);
    juce__errorNFR->setColour (juce::Label::textColourId, juce::Colour (0x9cff1b1b));
    juce__errorNFR->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__errorNFR->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));
    juce__errorNFR->setBounds (35, 258, 375, 18);

    juce__textLicenseSubmit.reset (new juce::ImageButton ("LicenseSubmit"));
    addAndMakeVisible (juce__textLicenseSubmit.get());
    juce__textLicenseSubmit->setButtonText (TRANS("new button"));
    juce__textLicenseSubmit->addListener (this);
    juce__textLicenseSubmit->setMouseCursor (juce::MouseCursor::PointingHandCursor);
    juce__textLicenseSubmit->setImages (false, true, true,
                                        juce::ImageCache::getFromMemory (EpicaAuthData::button_activate_up_png, EpicaAuthData::button_activate_up_pngSize), 1.000f, juce::Colour (0x00000000),
                                        juce::Image(), 1.000f, juce::Colour (0x00000000),
                                        juce::ImageCache::getFromMemory (EpicaAuthData::button_activate_down_png, EpicaAuthData::button_activate_down_pngSize), 1.000f, juce::Colour (0x00000000));
    juce__textLicenseSubmit->setBounds (35, 285, 375, 58);

    drawable1 = juce::Drawable::createFromImageData (EpicaAuthData::skin_nfr_auth_png, EpicaAuthData::skin_nfr_auth_pngSize);

    addChildComponent (validatingOverlay);

    setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
}

NFRAuth::~NFRAuth()
{
    juce__emailNFRInput = nullptr;
    juce__emailLabel = nullptr;
    juce__errorNFR = nullptr;
    juce__textLicenseSubmit = nullptr;
    drawable1 = nullptr;
}

//==============================================================================
void NFRAuth::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff323e44));

    {
        int x = 0, y = 0, width = epica_auth::kAuthWidth, height = epica_auth::kAuthHeight;
        g.setColour (juce::Colours::black);
        jassert (drawable1 != nullptr);
        if (drawable1 != nullptr)
            drawable1->drawWithin (g, juce::Rectangle<int> (x, y, width, height).toFloat(),
                                   juce::RectanglePlacement::stretchToFit, 1.000f);
    }
}

void NFRAuth::resized()
{
    validatingOverlay.setBounds (getLocalBounds());
}

void NFRAuth::buttonClicked (juce::Button* buttonThatWasClicked)
{
    if (buttonThatWasClicked != juce__textLicenseSubmit.get())
        return;

    if (isValidating) return;

    juce__errorNFR->setText("", juce::NotificationType::dontSendNotification);

    EpicaLib::Logger::info("NFR: submitting authorization");
    juce::String email = juce__emailNFRInput->getText()
        .replace(juce::String("\n"), juce::String(""))
        .trim();

    EpicaLib::Logger::debug("NFR: submittin email: " + email.toStdString());

    if (email.length() == 0) {
        EpicaLib::Logger::warning("NFR: Attempt to submit without email...");
        juce__errorNFR->setText(
            "Error: Please enter an email.", juce::NotificationType::dontSendNotification);
        return;
    }

    std::regex pattern("^[^@]+@[^@]+\\.[^@]+$");

    if (!std::regex_match(email.toStdString(), pattern)) {
        EpicaLib::Logger::warning("NFR: Attempt to submit an invalid email...");
        juce__errorNFR->setText(
            "Error: invalid email", juce::NotificationType::dontSendNotification);
        return;
    }

    juce::Component::SafePointer<NFRAuth> safeThis (this);

    EpicaLib::submitAuth (this, EpicaLib::LicenseKind::NFR, email, juce::String(),
        [safeThis] (bool validating) {
            if (safeThis != nullptr) safeThis->setValidating (validating);
        },
        [safeThis] (EpicaLib::AuthOutcome outcome) {
            if (safeThis == nullptr) return;

            switch (outcome.status)
            {
                case EpicaLib::AuthOutcome::Status::Success:
                    safeThis->juce__errorNFR->setText("", juce::NotificationType::dontSendNotification);
                    safeThis->success();
                    break;

                case EpicaLib::AuthOutcome::Status::TokenMismatch:
                    safeThis->juce__errorNFR->setText("", juce::NotificationType::dontSendNotification);
                    break;

                case EpicaLib::AuthOutcome::Status::HttpError:
                    if (outcome.httpStatus == 500) {
                        safeThis->addAndMakeVisible(safeThis->_error);
                    } else if (outcome.httpStatus == 401 || outcome.httpStatus == 403) {
                        safeThis->juce__errorNFR->setText(
                            outcome.serverBody, juce::NotificationType::dontSendNotification);
                    } else if (outcome.httpStatus == 404) {
                        safeThis->juce__errorNFR->setText(
                            "Error: Not found.", juce::NotificationType::dontSendNotification);
                    } else {
                        safeThis->juce__errorNFR->setText("", juce::NotificationType::dontSendNotification);
                    }
                    break;

                case EpicaLib::AuthOutcome::Status::NetworkError:
                    safeThis->addAndMakeVisible(safeThis->_error);
                    break;
            }
        });
}

//==============================================================================
void NFRAuth::setValidating (bool shouldValidate)
{
    isValidating = shouldValidate;

    juce__emailNFRInput->setEnabled(!shouldValidate);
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

void NFRAuth::timerCallback()
{
    validatingOverlay.pulse += 0.12f;
    validatingOverlay.repaint();
}
