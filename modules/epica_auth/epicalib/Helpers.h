#pragma once

#include <juce_core/juce_core.h>
#include <vector>
#include "./HTTPClient.h"
#include "./Platforms.h"

namespace EpicaLib {
namespace Helpers {

juce::String thousandsAsK(float value, int decimals);
int genRandomNumber(int options);
std::string getAuthFilePath(std::string fileName);
void removeAuthFile(std::string fileName);
void verifySession(std::string licenseId, std::string serialNumber);
void verifyNFRSession(std::string licenseId, std::string serialNumber);
bool createLogDirectories();
bool isAlphanumeric(unsigned char c);
std::string filterAlphanumeric(const std::string& input);
std::string getSerialNumber();
std::string getComputerName();

/** settings.json inside the plugin's folder under the Epica app-data folder. */
juce::File getSettingsFile();
/** Persists a single integer setting, merging it into the existing settings.json. */
void saveSettingValue(const juce::String& key, int value);
/** Reads a single integer setting, returning defaultValue when unset or unreadable. */
int loadSettingValue(const juce::String& key, int defaultValue);

} // namespace Helpers
} // namespace EpicaLib
