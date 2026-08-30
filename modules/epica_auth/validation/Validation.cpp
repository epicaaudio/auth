#include <fstream>
#include <string>
#include <vector>

#include "./Validation.h"
#include "../epicalib/Datetime.h"
#include "../epicalib/Helpers.h"
#include "../epicalib/Logger.h"
#include "../epicalib/Platforms.h"
#include "../epicalib/HTTPClient.h"
#include "../crypto/XOR.h"

// ---------------------------------------------------------------------------
// shared helpers (were validations/validationHelpers.cpp)
// ---------------------------------------------------------------------------

bool readFileToBuffer(const std::string& path, std::vector<char>& buffer) {
  std::ifstream file(path, std::ios::binary);
  if (!file || !file.is_open()) return false;
  file.seekg(0, std::ios::end);
  std::streamsize fileSize = file.tellg();
  if (fileSize <= 0) return false;
  file.seekg(0, std::ios::beg);
  buffer.resize(fileSize);
  file.read(buffer.data(), fileSize);
  return true;
}

std::string decryptBuffer(const std::vector<char>& buffer) {
    XOR xxx;
    std::vector<char> temp(buffer);
    return xxx.decrypt(temp.data(), temp.size());
}

// ---------------------------------------------------------------------------
// NFR (was validations/NFR/fileauth.cpp)
// ---------------------------------------------------------------------------

ValidationResult validateNFRFile(const std::string& path) {
  std::vector<char> buffer;

  if (!readFileToBuffer(path, buffer)) {
    EpicaLib::Logger::warning("NFR License not found at: " + path);
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string fileContent(buffer.data(), buffer.data() + buffer.size());
  if (fileContent == "expired") {
    EpicaLib::Logger::error("NFR License file content indicates it is expired");
    return {ValidationState::EXPIRED, true};
  }

  std::string decrypted = decryptBuffer(buffer);
  EpicaLib::Logger::debug("NFR: decrypted pattern: " + decrypted);
  size_t firstPipePos = decrypted.find("|");
  size_t secondPipePos = decrypted.find('|', firstPipePos + 1);

  if (firstPipePos == std::string::npos) {
    EpicaLib::Logger::error("NFR: invalid file content: ");
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string decodedSecret = decrypted.substr(firstPipePos + 1, secondPipePos - firstPipePos - 1);

  if (decodedSecret != std::string(SERVER_TOKEN)) {
    EpicaLib::Logger::error("NFR: Server token did not match");
    return {ValidationState::AUTH_ERROR, false};
  }

  return {ValidationState::VALID, true};
}

// ---------------------------------------------------------------------------
// trial file (was validations/trial/fileauth.cpp)
// ---------------------------------------------------------------------------

ValidationResult validateTrialFile(const std::string& path) {
  EpicaLib::Logger::info("validateTrialFile: " + path);
  std::vector<char> buffer;

  if (!readFileToBuffer(path, buffer)) {
    EpicaLib::Logger::error("Failed to open trial file at location: " + path);
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string decrypted = decryptBuffer(buffer);
  EpicaLib::Logger::info("decrypted content: " + decrypted);

  if (decrypted == "expired") {
    EpicaLib::Logger::error("trial expired");
    return {ValidationState::EXPIRED, false};
  }

  // NOTE: Backwards compat, to be deprecated
  if (decrypted.find("fetch-onedistortiontorulethemall") != std::string::npos) {
    EpicaLib::Logger::error("old trial file found");
    return {ValidationState::FETCH_MODE, false};
  }

  size_t separatorPos = decrypted.find("-");

  if (separatorPos == std::string::npos) {
    EpicaLib::Logger::error("invalid file content - could not find separator in decoded trial file");
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string fileKeyName = decrypted.substr(0, 5);

  if (fileKeyName == "trial") {
    std::string fileData = decrypted.substr(separatorPos + 1);
    std::time_t trialTime = 60 * 60 * 24 * 30; // 30 days
    std::time_t trialStartEpoch = EpicaLib::Datetime::isoToEpoch(&fileData);
    std::time_t trialEndEpoch = trialStartEpoch + trialTime;
    std::time_t now = EpicaLib::Datetime::epochNow();

    if (now < trialEndEpoch) return {ValidationState::VALID, true};
    EpicaLib::Logger::error("trial file expired");
    return {ValidationState::EXPIRED, false};
  }

  return {ValidationState::AUTH_ERROR, false};
}

// ---------------------------------------------------------------------------
// trial server auth (was validations/trial/serverauth.cpp)
// ---------------------------------------------------------------------------

ValidationResult performTrialServerAuthSync(const std::string& pluginSlug, const std::string& trialFilePath) {
  juce::String payload = juce::String(
    "{"
    "\"plugin\":\"" + juce::String(pluginSlug) + "\","
    "\"licenseType\":\"trial\","
    "\"computerSerial\":\"" + juce::String(EpicaLib::Helpers::getSerialNumber()) + "\","
    "\"computerName\":\"" + juce::String(EpicaLib::Helpers::getComputerName()) + "\""
    "}");

  juce::String fullPath = juce::String(std::string(AUTH_SERVER_URL) + "/api/auth-plugin");
  EpicaLib::HTTP::HTTPResponse response = EpicaLib::HTTP::POST(fullPath, payload);

  if (response.statusCode == 500) {
    EpicaLib::Logger::error("Unexpected response from the server, result is nullptr.");
    return {ValidationState::AUTH_ERROR, false};
  }

  int firstPipePos = response.body.indexOfChar(0, '|');

  if (firstPipePos == -1) {
    EpicaLib::Logger::error("TRIAL: Pipe character not found in response body.");
    return {ValidationState::AUTH_ERROR, false};
  }

  EpicaLib::Logger::debug("TRIAL: firstPipePooos: " + std::to_string(firstPipePos));
  int secondPipePos = response.body.indexOfChar(firstPipePos + 1, '|');

  EpicaLib::Logger::debug("TRIAL: secondPipePos: " + std::to_string(secondPipePos));

  // responses by mode
  // TRIAL MODE
  // fetch,expired,trial|SERVER_TOKEN|startdate
  juce::String pluginMode = response.body.substring(0, firstPipePos);
  juce::String serverToken = response.body.substring(firstPipePos + 1, firstPipePos + 1 + SERVER_TOKEN_SIZE);
  juce::String startdate = response.body.substring(secondPipePos + 1, secondPipePos + 1 + ISODATE_SIZE);

  EpicaLib::Logger::debug("TRIAL: response mode: " + pluginMode.toStdString());
  EpicaLib::Logger::debug("TRIAL: response token: " + serverToken.toStdString());
  EpicaLib::Logger::debug("TRIAL: startdate: " + startdate.toStdString());

  if (response.statusCode == 403) {
    juce::String pluginMode = response.body.substring(0, firstPipePos);

    if (pluginMode == juce::String("expired")) {
      std::ofstream trialLicenceFile(trialFilePath, std::ios::binary);
      XOR xxx;
      trialLicenceFile << xxx.encrypt("expired");
      trialLicenceFile.close();
      return {ValidationState::EXPIRED, false};
    }

    EpicaLib::Helpers::removeAuthFile("trial");
    return {ValidationState::AUTH_ERROR, false};
  }

  if (serverToken != juce::String(std::string(SERVER_TOKEN))) {
    EpicaLib::Logger::error("Server responded with 200 status but verification tokens do not match, may not be the real auth server...");
    return {ValidationState::AUTH_ERROR, false};
  }

  if (response.statusCode == 200) {
    EpicaLib::Logger::info("TRIAL: Server and local tokens match =)");

    // TODO: write expired to file
    if (pluginMode == juce::String("expired")) return {ValidationState::EXPIRED, false};

    if (pluginMode == juce::String("fetch") || pluginMode == juce::String("trial")) {
      EpicaLib::Logger::debug("TRIAL: triaLicensePath: " + trialFilePath);
      std::ofstream trialLicenceFile(trialFilePath, std::ios::binary);

      if (!trialLicenceFile) {
        std::ofstream(trialFilePath, std::ios::binary).close();
        EpicaLib::Platforms::changePermissions(trialFilePath.c_str(), 0777);
        trialLicenceFile.open(trialFilePath, std::ios::binary);
      }

      XOR xxx;
      std::string contentToEncrypt = std::string("trial-" + startdate.toStdString());
      EpicaLib::Logger::debug("TRIAL: content to encrypt: " + contentToEncrypt);
      trialLicenceFile << xxx.encrypt(contentToEncrypt);
      trialLicenceFile.close();

      if (pluginMode == juce::String("fetch")) return {ValidationState::VALID, true};
      if (pluginMode == juce::String("trial")) return {ValidationState::VALID, true};
    }

    return {ValidationState::AUTH_ERROR, false};
  }

  EpicaLib::Logger::error("TRIAL: Trial License request failed with status: " + std::to_string(response.statusCode));
  EpicaLib::Logger::debug("TRIAL: Trial License request failed with body: " + response.body.substring(0, 32).toStdString() + "...");
  return {ValidationState::AUTH_ERROR, false};
}

// ---------------------------------------------------------------------------
// live file (was validations/live/fileauth.cpp)
// ---------------------------------------------------------------------------

// LIVE MODE
// responses from server:        SERVER_TOKEN|mongoLicenseId
// saved encrypted on file:      serialNumber|SERVER_TOKEN|mongoLicenseId
// soft file validation, should not check computer serial (windows popup)
ValidationResult validateLiveFile(const std::string& path) {
  std::vector<char> buffer;

  if (!readFileToBuffer(path, buffer)) {
    EpicaLib::Logger::warning("License not found at: " + path);
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string decrypted = decryptBuffer(buffer);
  EpicaLib::Logger::debug("decrypted pattern: " + decrypted);
  std::string computerSerial = EpicaLib::Helpers::getSerialNumber();
  size_t firstPipePos = decrypted.find("|");
  size_t secondPipePos = decrypted.find('|', firstPipePos + 1);

  if (firstPipePos == std::string::npos) {
    EpicaLib::Logger::warning("first pipe pos not found");
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string decodedSerial = decrypted.substr(0, firstPipePos);
  std::string decodedSecret = decrypted.substr(firstPipePos + 1, SERVER_TOKEN_SIZE);
  std::string decodedLicenseId = decrypted.substr(secondPipePos + 1, MONGO_ID_SIZE);

  if (decodedSecret != std::string(SERVER_TOKEN)) {
    EpicaLib::Logger::error("Server token did not match");
    return {ValidationState::AUTH_ERROR, false};
  }

  return {ValidationState::VALID, true};
}

// ---------------------------------------------------------------------------
// NFR server round-trip (was epic-notes' validations/NFR/serverauth.cpp)
// Re-checks the machine's activation against the server and rewrites the file.
// ---------------------------------------------------------------------------

ValidationResult performNFRServerAuth(const std::string& pluginSlug, const std::string& nfrFilePath) {
  std::vector<char> buffer;

  if (!readFileToBuffer(nfrFilePath, buffer)) {
    EpicaLib::Logger::warning("NFR License not found at: " + nfrFilePath);
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string decrypted = decryptBuffer(buffer);
  EpicaLib::Logger::debug("NFR: decrypted pattern: " + decrypted);

  size_t firstPipePos = decrypted.find("|");
  size_t secondPipePos = decrypted.find('|', firstPipePos + 1);

  if (firstPipePos == std::string::npos) {
    EpicaLib::Helpers::removeAuthFile("nfrlicense");
    return {ValidationState::AUTH_ERROR, false};
  }

  juce::String computerSerial = juce::String(EpicaLib::Helpers::getSerialNumber());
  juce::String computerName = juce::String(EpicaLib::Helpers::getComputerName());
  std::string decodedSerial = decrypted.substr(0, firstPipePos);
  std::string decodedToken = decrypted.substr(firstPipePos + 1, 512);
  std::string decodedLicenseId = EpicaLib::Helpers::filterAlphanumeric(decrypted.substr(secondPipePos + 1, 24));

  if (decodedSerial != computerSerial) {
    EpicaLib::Logger::error("NFR: Serial number did not match");
    return {ValidationState::AUTH_ERROR, false};
  }

  if (decodedToken != std::string(SERVER_TOKEN)) {
    EpicaLib::Logger::error("NFR: Server token did not match");
    return {ValidationState::AUTH_ERROR, false};
  }

  juce::String payload = juce::String(
    "{"
    "\"plugin\":\"" + juce::String(pluginSlug) + "\","
    "\"licenseType\":\"NFR\","
    "\"licenseId\":\"" + decodedLicenseId + "\","
    "\"computerSerial\":\"" + computerSerial + "\","
    "\"computerName\":\"" + computerName + "\""
    "}");

  juce::String fullPath = juce::String(std::string(AUTH_SERVER_URL) + "/api/auth-plugin");
  juce::URL url(fullPath);
  juce::URL urlWithData = url.withPOSTData(payload);

  EpicaLib::Logger::info("NFR: submitting POST request to server...");
  EpicaLib::Logger::info("NFR: submitting payload: " + payload.toStdString());
  EpicaLib::Logger::debug("NFR: auth server URL: " + fullPath.toStdString());

  int statusCode;
  std::unique_ptr<juce::InputStream> inputStream = urlWithData.createInputStream(
    juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inPostData)
      .withExtraHeaders("Content-Type: application/json\nAuthorization: Bearer " + std::string(AUTHORIZATION_TOKEN))
      .withHttpRequestCmd ("POST")
      .withConnectionTimeoutMs (5000)
      .withStatusCode (&statusCode)
      .withNumRedirectsToFollow (1)
  );

  juce::InputStream * result = inputStream.get();

  if (result == nullptr) {
    EpicaLib::Logger::error("NFR: Unexpected response from the server, result is nullptr.");
    return {ValidationState::AUTH_ERROR, false};
  }

  juce::String rawResponse = result->readEntireStreamAsString();
  std::string responseBody = rawResponse.toStdString();
  EpicaLib::Logger::debug("NFR: response body: " + responseBody);

  if (statusCode == 200) {
    size_t rFirstPipePos = responseBody.find("|");
    std::string responseToken = responseBody.substr(0, rFirstPipePos);
    std::string responseLicenseId = responseBody.substr(rFirstPipePos + 1, rFirstPipePos + 24);
    EpicaLib::Logger::debug("NFR: response token: " + responseToken);

    if (responseToken != std::string(SERVER_TOKEN)) {
      EpicaLib::Logger::error("NFR: Server responded 200 but verification tokens do not match, may not be the real auth server...");
      return {ValidationState::AUTH_ERROR, false};
    }

    EpicaLib::Logger::info("NFR: Server and local tokens match =)");
    EpicaLib::Logger::debug("NFR: nfrFilePath: " + nfrFilePath);

    std::ofstream nfrLicenceFile(nfrFilePath, std::ios::binary);

    if (!nfrLicenceFile) {
      std::ofstream(nfrFilePath, std::ios::binary).close();
      EpicaLib::Platforms::changePermissions(nfrFilePath.c_str(), 0777);
      nfrLicenceFile.open(nfrFilePath, std::ios::binary);
    }

    XOR xxx = XOR();
    std::string contentToEncrypt = EpicaLib::Helpers::getSerialNumber()
        + std::string("|") + responseToken
        + std::string("|") + responseLicenseId;

    EpicaLib::Logger::debug("NFR: content to encrypt: " + contentToEncrypt);
    nfrLicenceFile << xxx.encrypt(contentToEncrypt);
    nfrLicenceFile.close();
    return {ValidationState::VALID, true};
  }

  EpicaLib::Logger::error("NFR: License request failed with status: " + std::to_string(statusCode));
  EpicaLib::Logger::debug("NFR: License request failed with body: " + responseBody.substr(0, 32) + "...");
  return {ValidationState::AUTH_ERROR, false};
}

// ---------------------------------------------------------------------------
// LIVE server round-trip (was epic-notes' validations/live/serverauth.cpp)
// ---------------------------------------------------------------------------

ValidationResult performLiveServerAuth(const std::string& pluginSlug, const std::string& liveFilePath) {
  std::vector<char> buffer;

  if (!readFileToBuffer(liveFilePath, buffer)) {
    EpicaLib::Logger::warning("License not found at: " + liveFilePath);
    return {ValidationState::AUTH_ERROR, false};
  }

  std::string decrypted = decryptBuffer(buffer);
  EpicaLib::Logger::debug("decrypted pattern: " + decrypted);

  size_t firstPipePos = decrypted.find("|");
  size_t secondPipePos = decrypted.find('|', firstPipePos + 1);

  if (firstPipePos == std::string::npos) {
    EpicaLib::Helpers::removeAuthFile("license");
    return {ValidationState::AUTH_ERROR, false};
  }

  juce::String computerSerial = juce::String(EpicaLib::Helpers::getSerialNumber());
  juce::String computerName = juce::String(EpicaLib::Helpers::getComputerName());
  std::string decodedSerial = decrypted.substr(0, firstPipePos);
  std::string decodedToken = decrypted.substr(firstPipePos + 1, secondPipePos - firstPipePos - 1);
  std::string decodedLicenseId = EpicaLib::Helpers::filterAlphanumeric(decrypted.substr(secondPipePos + 1, 24));

  if (decodedSerial != computerSerial) {
    EpicaLib::Logger::error("Serial number did not match");
    return {ValidationState::AUTH_ERROR, false};
  }

  if (decodedToken != std::string(SERVER_TOKEN)) {
    EpicaLib::Logger::error("Server token did not match");
    return {ValidationState::AUTH_ERROR, false};
  }

  juce::String payload = juce::String(
    "{"
    "\"plugin\":\"" + juce::String(pluginSlug) + "\","
    "\"licenseType\":\"Standard\","
    "\"licenseId\":\"" + decodedLicenseId + "\","
    "\"computerSerial\":\"" + computerSerial + "\","
    "\"computerName\":\"" + computerName + "\""
    "}");

  juce::String fullPath = juce::String(std::string(AUTH_SERVER_URL) + "/api/auth-plugin");
  juce::URL url(fullPath);
  juce::URL urlWithData = url.withPOSTData(payload);

  EpicaLib::Logger::info("submitting POST request to server...");
  EpicaLib::Logger::info("submitting payload: " + payload.toStdString());
  EpicaLib::Logger::debug("auth server URL: " + fullPath.toStdString());

  int statusCode;
  std::unique_ptr<juce::InputStream> inputStream = urlWithData.createInputStream(
    juce::URL::InputStreamOptions (juce::URL::ParameterHandling::inPostData)
      .withExtraHeaders("Content-Type: application/json\nAuthorization: Bearer " + std::string(AUTHORIZATION_TOKEN))
      .withHttpRequestCmd ("POST")
      .withConnectionTimeoutMs (5000)
      .withStatusCode (&statusCode)
      .withNumRedirectsToFollow (1)
  );

  juce::InputStream * result = inputStream.get();

  if (result == nullptr) {
    EpicaLib::Logger::error("Unexpected response from the server, result is nullptr.");
    return {ValidationState::AUTH_ERROR, false};
  }

  juce::String rawResponse = result->readEntireStreamAsString();
  std::string responseBody = rawResponse.toStdString();
  EpicaLib::Logger::debug("response body: " + responseBody);

  if (statusCode == 200) {
    size_t rFirstPipePos = responseBody.find("|");
    std::string responseToken = responseBody.substr(0, rFirstPipePos);
    std::string responseLicenseId = responseBody.substr(rFirstPipePos + 1, rFirstPipePos + 24);
    EpicaLib::Logger::debug("response token: " + responseToken);

    if (responseToken != std::string(SERVER_TOKEN)) {
      EpicaLib::Logger::error("Server responded 200 but verification tokens do not match, may not be the real auth server...");
      return {ValidationState::AUTH_ERROR, false};
    }

    EpicaLib::Logger::info("LIVE: Server and local tokens match =)");
    EpicaLib::Logger::debug("LIVE: liveFilePath: " + liveFilePath);

    std::ofstream liveLicenceFile(liveFilePath, std::ios::binary);

    if (!liveLicenceFile) {
      std::ofstream(liveFilePath, std::ios::binary).close();
      EpicaLib::Platforms::changePermissions(liveFilePath.c_str(), 0777);
      liveLicenceFile.open(liveFilePath, std::ios::binary);
    }

    XOR xxx = XOR();
    std::string contentToEncrypt = EpicaLib::Helpers::getSerialNumber()
        + std::string("|") + responseToken
        + std::string("|") + responseLicenseId;

    EpicaLib::Logger::debug("LIVE: content to encrypt: " + contentToEncrypt);
    liveLicenceFile << xxx.encrypt(contentToEncrypt);
    liveLicenceFile.close();
    return {ValidationState::VALID, true};
  }

  EpicaLib::Logger::error("LIVE: License request failed with status: " + std::to_string(statusCode));
  EpicaLib::Logger::debug("LIVE: License request failed with body: " + responseBody.substr(0, 32) + "...");
  return {ValidationState::AUTH_ERROR, false};
}
