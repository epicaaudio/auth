#pragma once

#include <juce_graphics/juce_graphics.h>
#include <EpicaAuthData.h>

namespace EpicaLib
{
    namespace Fonts
    {
        inline juce::Font aldrich (float height)
        {
            static auto typeface = juce::Typeface::createSystemTypefaceFor (
                EpicaAuthData::AldrichRegular_ttf, EpicaAuthData::AldrichRegular_ttfSize);
            return juce::Font (typeface).withHeight (height);
        }

        inline juce::Font mulish (float height)
        {
            static auto typeface = juce::Typeface::createSystemTypefaceFor (
                EpicaAuthData::MulishRegular_ttf, EpicaAuthData::MulishRegular_ttfSize);
            return juce::Font (typeface).withHeight (height);
        }
    }
}
