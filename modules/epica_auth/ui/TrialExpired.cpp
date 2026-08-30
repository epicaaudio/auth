/*
  ==============================================================================

  Shared Epica auth screen. Fixed 445x618 canvas, identical across all plugins.

  ==============================================================================
*/

#include <EpicaAuthData.h>
#include "TrialExpired.h"
#include "AuthCanvas.h"

//==============================================================================
TrialExpired::TrialExpired ()
{
    juce__buyNowButton.reset (new juce::ImageButton ("buyNow"));
    addAndMakeVisible (juce__buyNowButton.get());
    juce__buyNowButton->setButtonText (TRANS("new button"));
    juce__buyNowButton->addListener (this);
    juce__buyNowButton->setMouseCursor (juce::MouseCursor::PointingHandCursor);

    juce__buyNowButton->setImages (false, true, true,
                                   juce::ImageCache::getFromMemory (EpicaAuthData::button_buy_now_up_png, EpicaAuthData::button_buy_now_up_pngSize), 0.880f, juce::Colour (0x00000000),
                                   juce::Image(), 1.000f, juce::Colour (0x00000000),
                                   juce::ImageCache::getFromMemory (EpicaAuthData::button_buy_now_down_png, EpicaAuthData::button_buy_now_down_pngSize), 1.000f, juce::Colour (0x00000000));
    juce__buyNowButton->setBounds (123, 463, 200, 58);

    juce__label.reset (new juce::Label ("new label",
                                        TRANS("TRIAL EXPIRED")));
    addAndMakeVisible (juce__label.get());
    juce__label->setFont (juce::Font (37.50f, juce::Font::plain).withTypefaceStyle ("Bold"));
    juce__label->setJustificationType (juce::Justification::centred);
    juce__label->setEditable (false, false, false);
    juce__label->setColour (juce::Label::textColourId, juce::Colours::white);
    juce__label->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__label->setBounds (35, 188, 375, 40);

    drawable1 = juce::Drawable::createFromImageData (EpicaAuthData::skin_trial_expired_png, EpicaAuthData::skin_trial_expired_pngSize);

    setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
}

TrialExpired::~TrialExpired()
{
    juce__buyNowButton = nullptr;
    juce__label = nullptr;
    drawable1 = nullptr;
}

//==============================================================================
void TrialExpired::paint (juce::Graphics& g)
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

void TrialExpired::resized()
{
}

void TrialExpired::buttonClicked (juce::Button* buttonThatWasClicked)
{
    if (buttonThatWasClicked == juce__buyNowButton.get())
    {
        juce::URL url (juce::String (std::string (AUTH_SERVER_URL) + "/products/" + std::string (PLUGIN_SLUG)));
        url.launchInDefaultBrowser();
    }
}
