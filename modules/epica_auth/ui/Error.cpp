/*
  ==============================================================================

  Shared Epica auth screen. Fixed 534x741 canvas, identical across all plugins.

  ==============================================================================
*/

#include <EpicaAuthData.h>
#include "AuthCanvas.h"
#include "Fonts.h"
#include "Error.h"

//==============================================================================
Error::Error ()
{
    juce__label2.reset (new juce::Label ("new label",
                                         TRANS("Please contact our support team for help.")));
    addAndMakeVisible (juce__label2.get());
    juce__label2->setFont (EpicaLib::Fonts::mulish (24.00f));
    juce__label2->setJustificationType (juce::Justification::centred);
    juce__label2->setEditable (false, false, false);
    juce__label2->setColour (juce::Label::textColourId, juce::Colour (0x6bbb1515));
    juce__label2->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label2->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__label2->setBounds (42, 294, 450, 36);

    juce__contactSupportButton.reset (new juce::ImageButton ("contactSupport"));
    addAndMakeVisible (juce__contactSupportButton.get());
    juce__contactSupportButton->addListener (this);
    juce__contactSupportButton->setMouseCursor (juce::MouseCursor::PointingHandCursor);

    juce__contactSupportButton->setImages (false, true, true,
                                           juce::ImageCache::getFromMemory (EpicaAuthData::button_contact_support_up_png, EpicaAuthData::button_contact_support_up_pngSize), 1.000f, juce::Colour (0x00000000),
                                           juce::Image(), 1.000f, juce::Colour (0x00000000),
                                           juce::ImageCache::getFromMemory (EpicaAuthData::button_contact_support_down_png, EpicaAuthData::button_contact_support_down_pngSize), 1.000f, juce::Colour (0x00000000));
    juce__contactSupportButton->setBounds (102, 390, 330, 75);

    juce__label3.reset (new juce::Label ("new label",
                                         TRANS("ERROR")));
    addAndMakeVisible (juce__label3.get());
    juce__label3->setFont (EpicaLib::Fonts::aldrich (45.00f));
    juce__label3->setJustificationType (juce::Justification::centred);
    juce__label3->setEditable (false, false, false);
    juce__label3->setColour (juce::Label::textColourId, juce::Colour (0x6bbb1515));
    juce__label3->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label3->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__label3->setBounds (42, 225, 450, 60);

    drawable1 = juce::Drawable::createFromImageData (EpicaAuthData::skin_error_png, EpicaAuthData::skin_error_pngSize);

    setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
}

Error::~Error()
{
    juce__label2 = nullptr;
    juce__label3 = nullptr;
    juce__contactSupportButton = nullptr;
    drawable1 = nullptr;
}

//==============================================================================
void Error::paint (juce::Graphics& g)
{
    {
        int x = 0, y = 0, width = epica_auth::kAuthWidth, height = epica_auth::kAuthHeight;
        g.setColour (juce::Colours::black);
        jassert (drawable1 != nullptr);
        if (drawable1 != nullptr)
            drawable1->drawWithin (g, juce::Rectangle<int> (x, y, width, height).toFloat(),
                                   juce::RectanglePlacement::stretchToFit, 1.000f);
    }
}

void Error::resized()
{
}

void Error::buttonClicked (juce::Button* buttonThatWasClicked)
{
    if (buttonThatWasClicked == juce__contactSupportButton.get())
    {
        juce::URL("mailto:support@epicaaudio.com").launchInDefaultBrowser();
    }
}
