#pragma once

#include <string>
#include "../epica_auth_AuthConstants.h"

// License-file and trial server validation, formerly the per-plugin
// ui/<name>UI/Source/validations/* unity includes. Consumed by the plugin's
// src/Plugin.cpp at createPluginFilter() time and by the StartTrial screen.

struct ValidationResult {
  ValidationState state;
  bool initialized;
};

ValidationResult validateTrialFile(const std::string& path);
ValidationResult validateNFRFile(const std::string& path);
ValidationResult validateLiveFile(const std::string& path);
ValidationResult performTrialServerAuthSync(const std::string& pluginSlug,
                                            const std::string& trialFilePath);
