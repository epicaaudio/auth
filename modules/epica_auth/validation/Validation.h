#pragma once

#include <string>
#include <vector>
#include "../epica_auth_AuthConstants.h"

// License-file and server validation, formerly the per-plugin
// ui/<name>UI/Source/validations/* (and epic-notes' Source/validations/*) unity
// includes. Consumed by the plugin's startup validation and by the StartTrial screen.

struct ValidationResult {
  ValidationState state;
  bool initialized;
};

// low-level helpers (were static in validationHelpers.cpp)
bool readFileToBuffer(const std::string& path, std::vector<char>& buffer);
std::string decryptBuffer(const std::vector<char>& buffer);

// file-only checks
ValidationResult validateTrialFile(const std::string& path);
ValidationResult validateNFRFile(const std::string& path);
ValidationResult validateLiveFile(const std::string& path);

// server round-trips (write the encrypted license file on success)
ValidationResult performTrialServerAuthSync(const std::string& pluginSlug,
                                            const std::string& trialFilePath);
ValidationResult performNFRServerAuth(const std::string& pluginSlug,
                                      const std::string& nfrFilePath);
ValidationResult performLiveServerAuth(const std::string& pluginSlug,
                                       const std::string& liveFilePath);
