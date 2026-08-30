/*
  ==============================================================================

  Shared Epica auth screen. Fixed 534x741 canvas, identical across all plugins.

  ==============================================================================
*/

#include <EpicaAuthData.h>
#include "NFRExpired.h"
#include "AuthCanvas.h"

//==============================================================================
NFRExpired::NFRExpired ()
{
    juce__label.reset (new juce::Label ("new label",
                                        TRANS("NFR EXPIRED")));
    addAndMakeVisible (juce__label.get());
    juce__label->setFont (juce::Font (45.00f, juce::Font::plain).withTypefaceStyle ("Bold"));
    juce__label->setJustificationType (juce::Justification::centred);
    juce__label->setEditable (false, false, false);
    juce__label->setColour (juce::Label::textColourId, juce::Colours::white);
    juce__label->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__label->setBounds (42, 255, 450, 51);

    juce__label2.reset (new juce::Label ("new label",
                                         TRANS("For license renewal, contact us at")));
    addAndMakeVisible (juce__label2.get());
    juce__label2->setFont (juce::Font (22.50f, juce::Font::plain).withTypefaceStyle ("Regular"));
    juce__label2->setJustificationType (juce::Justification::centred);
    juce__label2->setEditable (false, false, false);
    juce__label2->setColour (juce::Label::textColourId, juce::Colours::white);
    juce__label2->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label2->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__label2->setBounds (42, 324, 450, 27);

    juce__label3.reset (new juce::Label ("new label",
                                         TRANS("support@epicaaudio.com")));
    addAndMakeVisible (juce__label3.get());
    juce__label3->setFont (juce::Font (22.50f, juce::Font::plain).withTypefaceStyle ("Regular"));
    juce__label3->setJustificationType (juce::Justification::centred);
    juce__label3->setEditable (false, false, false);
    juce__label3->setColour (juce::Label::textColourId, juce::Colours::white);
    juce__label3->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label3->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__label3->setBounds (42, 360, 450, 27);

    drawable1 = juce::Drawable::createFromImageData (EpicaAuthData::skin_nfr_expired_png, EpicaAuthData::skin_nfr_expired_pngSize);

    setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
}

NFRExpired::~NFRExpired()
{
    juce__label = nullptr;
    juce__label2 = nullptr;
    juce__label3 = nullptr;
    drawable1 = nullptr;
}

//==============================================================================
void NFRExpired::paint (juce::Graphics& g)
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

void NFRExpired::resized()
{
}
