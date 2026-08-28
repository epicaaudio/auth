#include <fstream>
#include "./AuthClient.h"
#include "../epica_auth_AuthConstants.h"
#include "../epicalib/Helpers.h"
#include "../epicalib/Platforms.h"
#include "../epicalib/Logger.h"
#include "../crypto/XOR.h"

namespace EpicaLib {

namespace {

juce::String buildPayload (LicenseKind kind, const juce::String& email, const juce::String& license)
{
    const juce::String computerSerial (EpicaLib::Helpers::getSerialNumber());
    const juce::String computerName   (EpicaLib::Helpers::getComputerName());
    const juce::String licenseType = (kind == LicenseKind::NFR) ? "NFR" : "Standard";
    const juce::String licenseField = (kind == LicenseKind::NFR) ? juce::String() : license;

    return juce::String (
        "{\"plugin\":\"" + juce::String (std::string (PLUGIN_SLUG))
        + "\",\"email\":\"" + email
        + "\",\"licenseType\":\"" + licenseType
        + "\",\"license\":\"" + licenseField
        + "\",\"computerSerial\":\"" + computerSerial
        + "\",\"computerName\":\"" + computerName + "\"}");
}

// Verifies the server token and writes the encrypted license file.
// Returns the populated AuthOutcome (Success or TokenMismatch).
AuthOutcome finishSuccessResponse (LicenseKind kind, const juce::String& response)
{
    const std::string responseStd = response.toStdString();
    const size_t firstPipePos = responseStd.find ("|");
    const std::string responseToken = responseStd.substr (0, firstPipePos);
    const std::string responseLicenseId = responseStd.substr (firstPipePos + 1, firstPipePos + MONGO_ID_SIZE);

    EpicaLib::Logger::debug ("response token: " + responseToken);
    EpicaLib::Logger::debug ("response license id: " + responseLicenseId);

    if (responseToken != std::string (SERVER_TOKEN))
    {
        EpicaLib::Logger::error ("Server responded 200 but verification tokens do not match, may not be the real auth server...");
        AuthOutcome outcome;
        outcome.status = AuthOutcome::Status::TokenMismatch;
        outcome.httpStatus = 200;
        outcome.serverBody = response;
        return outcome;
    }

    EpicaLib::Logger::info ("Server and local tokens match =)");

    const char* fileName = (kind == LicenseKind::NFR) ? "nfrlicense" : "license";
    const std::string licensePath = EpicaLib::Helpers::getAuthFilePath (fileName);

    std::ofstream licenceFile (licensePath, std::ios::binary);
    if (! licenceFile)
    {
        std::ofstream (licensePath, std::ios::binary).close();
        EpicaLib::Platforms::changePermissions (licensePath, 0777);
        licenceFile.open (licensePath, std::ios::binary);
    }

    XOR xxx;
    const std::string contentToEncrypt = EpicaLib::Helpers::getSerialNumber()
        + std::string ("|") + responseToken
        + std::string ("|") + responseLicenseId;

    EpicaLib::Logger::debug ("content to encrypt: " + contentToEncrypt);
    licenceFile << xxx.encrypt (contentToEncrypt);
    licenceFile.close();
    EpicaLib::Logger::debug ("saving encrypted license to: " + licensePath);

    AuthOutcome outcome;
    outcome.status = AuthOutcome::Status::Success;
    outcome.httpStatus = 200;
    outcome.serverBody = response;
    outcome.licenseId = juce::String (responseLicenseId);
    return outcome;
}

} // namespace

void submitAuth (juce::Component* owner,
                 LicenseKind kind,
                 juce::String email,
                 juce::String license,
                 std::function<void(bool)> onValidating,
                 std::function<void(AuthOutcome)> onComplete)
{
    if (onValidating) onValidating (true);

    juce::Component::SafePointer<juce::Component> safeOwner (owner);

    juce::Thread::launch ([safeOwner, kind, email, license, onValidating, onComplete]() mutable
    {
        const juce::String payload = buildPayload (kind, email, license);
        const juce::String fullPath = juce::String (std::string (AUTH_SERVER_URL) + "/api/auth-plugin");

        EpicaLib::Logger::info ("submitting POST request to server...");
        EpicaLib::Logger::info ("submitting payload: " + payload.toStdString());
        EpicaLib::Logger::debug ("auth server URL: " + fullPath.toStdString());

        juce::URL url = juce::URL (fullPath).withPOSTData (payload);

        int statusCode = 0;
        std::unique_ptr<juce::InputStream> inputStream = url.createInputStream (
            juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inPostData)
                .withExtraHeaders ("Content-Type: application/json\nAuthorization: Bearer " + std::string (AUTHORIZATION_TOKEN))
                .withHttpRequestCmd ("POST")
                .withConnectionTimeoutMs (30000)
                .withStatusCode (&statusCode)
                .withNumRedirectsToFollow (2));

        const bool requestFailed = (inputStream == nullptr);
        const juce::String response = requestFailed ? juce::String()
                                                    : inputStream->readEntireStreamAsString();

        juce::MessageManager::callAsync ([safeOwner, kind, requestFailed, statusCode, response, onValidating, onComplete]()
        {
            if (safeOwner == nullptr) return;
            if (onValidating) onValidating (false);
            if (! onComplete) return;

            if (requestFailed)
            {
                EpicaLib::Logger::error ("Unexpected response from the server, result is nullptr.");
                AuthOutcome outcome;
                outcome.status = AuthOutcome::Status::NetworkError;
                onComplete (outcome);
                return;
            }

            if (statusCode == 200)
            {
                EpicaLib::Logger::info ("Success license, response 200.");
                EpicaLib::Logger::debug ("response from server: " + response.toStdString());
                onComplete (finishSuccessResponse (kind, response));
                return;
            }

            EpicaLib::Logger::error ("License request failed with status: " + std::to_string (statusCode));
            AuthOutcome outcome;
            outcome.status = AuthOutcome::Status::HttpError;
            outcome.httpStatus = statusCode;
            outcome.serverBody = response;
            onComplete (outcome);
        });
    });
}

} // namespace EpicaLib
