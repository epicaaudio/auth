/*
  ==============================================================================

  Shared Epica auth screen. Fixed 534x741 canvas, identical across all plugins.

  ==============================================================================
*/

#include <chrono>
#include <ctime>
#include <fstream>

#include <EpicaAuthData.h>
#include "StartTrial.h"
#include "AuthCanvas.h"
#include "../epica_auth_AuthConstants.h"
#include "../epicalib/Datetime.h"
#include "../epicalib/Platforms.h"
#include "../epicalib/Helpers.h"
#include "../epicalib/Logger.h"
#include "../crypto/XOR.h"
#include "../validation/Validation.h"

//==============================================================================
StartTrial::StartTrial (std::function<void()> openPlugin, std::function<void()> trialExpired)
    : handleStartButtonClick(openPlugin), handleTrialExpired(trialExpired)
{
    juce__StartTrialButton.reset (new juce::ImageButton ("new button"));
    addAndMakeVisible (juce__StartTrialButton.get());
    juce__StartTrialButton->addListener (this);
    juce__StartTrialButton->setMouseCursor (juce::MouseCursor::PointingHandCursor);

    juce__StartTrialButton->setImages (false, true, true,
                                       juce::ImageCache::getFromMemory (EpicaAuthData::button_start_trial_up_png, EpicaAuthData::button_start_trial_up_pngSize), 1.000f, juce::Colour (0x00000000),
                                       juce::Image(), 1.000f, juce::Colour (0x00000000),
                                       juce::ImageCache::getFromMemory (EpicaAuthData::button_start_trial_down_png, EpicaAuthData::button_start_trial_down_pngSize), 1.000f, juce::Colour (0x00000000));
    juce__StartTrialButton->setBounds (42, 450, 450, 69);

    drawable1 = juce::Drawable::createFromImageData (EpicaAuthData::skin_start_trial_png, EpicaAuthData::skin_start_trial_pngSize);

    addChildComponent (validatingOverlay);

    setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
}

StartTrial::~StartTrial()
{
    juce__StartTrialButton = nullptr;
    drawable1 = nullptr;
}

//==============================================================================
void StartTrial::paint (juce::Graphics& g)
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

void StartTrial::resized()
{
    validatingOverlay.setBounds (getLocalBounds());
}

void StartTrial::buttonClicked (juce::Button* buttonThatWasClicked)
{
    if (buttonThatWasClicked == juce__StartTrialButton.get())
    {
        if (isValidating) return;
        beginTrialRequest();
    }
}

//==============================================================================
void StartTrial::setValidating (bool shouldValidate)
{
    isValidating = shouldValidate;

    juce__StartTrialButton->setEnabled(!shouldValidate);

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

void StartTrial::timerCallback()
{
    validatingOverlay.pulse += 0.12f;
    validatingOverlay.repaint();
}

void StartTrial::beginTrialRequest()
{
    setValidating(true);

    juce::Component::SafePointer<StartTrial> safeThis (this);

    juce::Thread::launch([safeThis]() mutable
    {
        EpicaLib::Logger::info("Starting trial...");
        std::string trialFilePath = EpicaLib::Helpers::getAuthFilePath("trial");

        ValidationResult validation = performTrialServerAuthSync(std::string(PLUGIN_SLUG), trialFilePath);

        juce::MessageManager::callAsync([safeThis, validation, trialFilePath]()
        {
            if (safeThis == nullptr) return;
            safeThis->setValidating(false);

            if (validation.state == ValidationState::EXPIRED) {
                safeThis->handleTrialExpired();
                return;
            }

            juce::File epicaFolder = juce::File(EpicaLib::Platforms::getEpicaFolder());

            if (!epicaFolder.exists()) EpicaLib::Platforms::createEpicaDir(EpicaLib::Platforms::getEpicaFolder(), 0777);

            std::ofstream outputFile(trialFilePath, std::ios::trunc);
            XOR xxx = XOR();
            outputFile << xxx.encrypt("trial-" + EpicaLib::Datetime::isoNow());
            outputFile.close();
            safeThis->handleStartButtonClick();
        });
    });
}
