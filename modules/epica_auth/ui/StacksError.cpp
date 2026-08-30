/*
  ==============================================================================

  Shared Epica auth screen. Fixed 534x741 canvas, identical across all plugins.

  ==============================================================================
*/

#include <EpicaAuthData.h>
#include "StacksError.h"
#include "AuthCanvas.h"

//==============================================================================
StacksError::StacksError ()
{
    juce__error_description.reset (new juce::Label ("ErrorDescription",
                                                    juce::String()));
    addAndMakeVisible (juce__error_description.get());
    juce__error_description->setFont (juce::Font (18.00f, juce::Font::plain).withTypefaceStyle ("Regular"));
    juce__error_description->setJustificationType (juce::Justification::centred);
    juce__error_description->setEditable (false, false, false);
    juce__error_description->setColour (juce::Label::textColourId, juce::Colour (0x6bbb1515));
    juce__error_description->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__error_description->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__error_description->setBounds (42, 294, 450, 150);

    juce__label3.reset (new juce::Label ("new label",
                                         TRANS("ERROR")));
    addAndMakeVisible (juce__label3.get());
    juce__label3->setFont (juce::Font (45.00f, juce::Font::plain).withTypefaceStyle ("Bold"));
    juce__label3->setJustificationType (juce::Justification::centred);
    juce__label3->setEditable (false, false, false);
    juce__label3->setColour (juce::Label::textColourId, juce::Colour (0x6bbb1515));
    juce__label3->setColour (juce::TextEditor::textColourId, juce::Colours::black);
    juce__label3->setColour (juce::TextEditor::backgroundColourId, juce::Colour (0x00000000));

    juce__label3->setBounds (42, 212, 450, 60);

    drawable1 = juce::Drawable::createFromImageData (EpicaAuthData::skin_error_png, EpicaAuthData::skin_error_pngSize);

    setSize (epica_auth::kAuthWidth, epica_auth::kAuthHeight);
}

StacksError::~StacksError()
{
    juce__error_description = nullptr;
    juce__label3 = nullptr;
    drawable1 = nullptr;
}

//==============================================================================
void StacksError::paint (juce::Graphics& g)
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

void StacksError::resized()
{
}

//==============================================================================
void StacksError::setStacksErrorMessage (const juce::String& errorMessage)
{
    if (juce__error_description != nullptr)
        juce__error_description->setText (errorMessage, juce::dontSendNotification);
}
