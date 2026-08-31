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

// server round-trip (writes the encrypted license file on success)
ValidationResult performTrialServerAuthSync(const std::string& pluginSlug,
                                            const std::string& trialFilePath);

// NOTE: NFR and Standard/Live licenses have no synchronous server round-trip here.
// Their periodic re-check is a non-blocking, fire-and-forget session ping run from
// the plugin's startup path via EpicaLib::Helpers::verifyNFRSession / verifySession
// (POST /api/auth-plugin-session), which deletes/expires the local license file on
// a 4xx so revocation takes effect on the next launch. Do not reintroduce a
// blocking performNFRServerAuth / performLiveServerAuth without a deliberate
// decision to gate load on a network call.
