#include "./HTTPClient.h"
#include "./Logger.h"

namespace EpicaLib {
namespace HTTP {

EpicaLib::HTTP::HTTPResponse POST (juce::String targetUrl, juce::String payload) {
  try {
    juce::URL url(targetUrl);
    juce::URL urlWithData = url.withPOSTData(payload);

    EpicaLib::Logger::info("submitting POST request to server...");
    EpicaLib::Logger::info("submitting payload: " + payload.toStdString());
    EpicaLib::Logger::debug("auth server URL: " + targetUrl.toStdString());
    EpicaLib::Logger::debug("authorization token: " + std::string(AUTHORIZATION_TOKEN));

    int statusCode = 0;
    std::string responseBody;

    std::unique_ptr<juce::InputStream> inputStream = urlWithData.createInputStream(
      juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inPostData)
        .withExtraHeaders("Content-Type: application/json\nAuthorization: Bearer " + std::string(AUTHORIZATION_TOKEN))
        .withHttpRequestCmd ("POST")
        .withConnectionTimeoutMs (30000)
        .withStatusCode (&statusCode)
        .withNumRedirectsToFollow (2)
    );

    juce::InputStream * result = inputStream.get();

    if (result == nullptr) {
      EpicaLib::Logger::error("Unexpected response from the server, result is nullptr.");
      return EpicaLib::HTTP::HTTPResponse{500, ""};
    }

    juce::String response = result->readEntireStreamAsString();
    responseBody = response.toStdString();
    EpicaLib::Logger::debug("HTTP: response status: " + std::to_string(statusCode));
    EpicaLib::Logger::debug("HTTP: response body: " + responseBody);

    return EpicaLib::HTTP::HTTPResponse{statusCode, juce::String(responseBody)};
  } catch (const std::exception& e) {
    EpicaLib::Logger::error(std::string("Exception in HTTP POST: ") + e.what());
    return EpicaLib::HTTP::HTTPResponse{500, juce::String("")};
  } catch (...) {
    EpicaLib::Logger::error("Unknown exception in HTTP POST");
    return EpicaLib::HTTP::HTTPResponse{500, juce::String("")};
  }
}

} // namespace HTTP
} // namespace EpicaLib
