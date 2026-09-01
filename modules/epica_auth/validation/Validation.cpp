#include <fstream>
#include <string>
#include <thread>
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
// file validation + occasional non-blocking server "session" re-check
// (was the readLicenseFile + dice-roll block copy-pasted into every plugin's
//  createPluginFilter(); see Validation.h for the contract)
// ---------------------------------------------------------------------------

namespace {

// Decrypts a validated live/NFR license file (serialNumber|SERVER_TOKEN|licenseId)
// and pulls out the two fields the session ping needs. `parsed` is false only for
// a file that would also have failed validateLiveFile / validateNFRFile, so in
// practice this never fails on the VALID path.
struct SessionPingFields {
  bool parsed = false;
  std::string licenseId;
  std::string serialFromFile;
};

SessionPingFields parseSessionPingFields(const std::string& filePath) {
  std::vector<char> buffer;
  if (!readFileToBuffer(filePath, buffer)) return {};

  const std::string decrypted = decryptBuffer(buffer);
  const size_t firstPipePos = decrypted.find('|');
  if (firstPipePos == std::string::npos) return {};
  const size_t secondPipePos = decrypted.find('|', firstPipePos + 1);
  if (secondPipePos == std::string::npos) return {};

  SessionPingFields fields;
  fields.parsed = true;
  fields.serialFromFile = decrypted.substr(0, firstPipePos);
  fields.licenseId = EpicaLib::Helpers::filterAlphanumeric(
      decrypted.substr(secondPipePos + 1, MONGO_ID_SIZE));
  return fields;
}

// Fires verifyNFRSession / verifySession on a detached thread, exactly as the old
// inline plugin code did. The ping does its own blocking HTTP + file rewrite and
// touches no JUCE UI, so a raw std::thread is fine here.
void spawnSessionPing(bool nfr, const std::string& filePath) {
  const SessionPingFields fields = parseSessionPingFields(filePath);
  if (!fields.parsed) {
    EpicaLib::Logger::warning(
        "session re-check: could not parse a VALID license file, skipping ping: " + filePath);
    return;
  }

  void (*pingFn)(std::string, std::string) =
      nfr ? &EpicaLib::Helpers::verifyNFRSession : &EpicaLib::Helpers::verifySession;
  std::thread(pingFn, fields.licenseId, fields.serialFromFile).detach();
}

} // namespace

ValidationResult validateNFRWithSessionCheck(const std::string& nfrFilePath, int sessionCheckOdds) {
  const ValidationResult fileResult = validateNFRFile(nfrFilePath);

  if (fileResult.state == ValidationState::EXPIRED) {
    EpicaLib::Platforms::removeFile(nfrFilePath);
    return fileResult;
  }
  if (fileResult.state != ValidationState::VALID) return fileResult;

  const int diceRoll = EpicaLib::Helpers::genRandomNumber(sessionCheckOdds);
  EpicaLib::Logger::debug("NFR session-check diceRoll: " + std::to_string(diceRoll));
  if (diceRoll == 1) {
    EpicaLib::Logger::info("NFR: session-check roll hit, pinging server in background");
    spawnSessionPing(/*nfr=*/true, nfrFilePath);
  }

  return fileResult;
}

ValidationResult validateLiveWithSessionCheck(const std::string& liveFilePath, int sessionCheckOdds) {
  const ValidationResult fileResult = validateLiveFile(liveFilePath);

  if (fileResult.state != ValidationState::VALID) return fileResult;

  const int diceRoll = EpicaLib::Helpers::genRandomNumber(sessionCheckOdds);
  EpicaLib::Logger::debug("LIVE session-check diceRoll: " + std::to_string(diceRoll));
  if (diceRoll == 1) {
    EpicaLib::Logger::info("LIVE: session-check roll hit, pinging server in background");
    spawnSessionPing(/*nfr=*/false, liveFilePath);
  }

  return fileResult;
}

ValidationResult validateTrialWithServerCheck(const std::string& pluginSlug,
                                              const std::string& trialFilePath,
                                              const std::string& hardExpiryIso,
                                              int serverCheckOdds) {
  if (EpicaLib::Datetime::epochNow() > EpicaLib::Datetime::isoToEpoch(&hardExpiryIso)) {
    EpicaLib::Logger::info("TRIAL: past hard expiry " + hardExpiryIso);
    return {ValidationState::EXPIRED, false};
  }

  if (!EpicaLib::Platforms::fileExists(trialFilePath)) {
    EpicaLib::Logger::warning("TRIAL: no local trial file, deferring to StartTrial screen");
    return {ValidationState::FETCH_MODE, false};
  }

  const int diceRoll = EpicaLib::Helpers::genRandomNumber(serverCheckOdds);
  EpicaLib::Logger::debug("TRIAL server-check diceRoll: " + std::to_string(diceRoll));
  if (diceRoll == 1) {
    EpicaLib::Logger::info("TRIAL: server-check roll hit, refreshing trial file in background");
    // performTrialServerAuthSync does the blocking POST + file rewrite/delete; run
    // it detached and ignore the result. A server-side expiry/revocation therefore
    // lands on the next launch, when validateTrialFile sees the rewritten file.
    std::thread(performTrialServerAuthSync, pluginSlug, trialFilePath).detach();
  }

  return validateTrialFile(trialFilePath);
}
