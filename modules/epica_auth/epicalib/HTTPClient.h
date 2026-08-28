#pragma once

#include <string>
#include <juce_core/juce_core.h>

namespace EpicaLib {
namespace HTTP {

struct HTTPResponse {
    int statusCode;
    juce::String body;
};

HTTPResponse POST(juce::String url, juce::String payload);

} // namespace HTTP
} // namespace EpicaLib
