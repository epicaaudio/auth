#include <cmath>
#include <random>
#include <fstream>
#include <array>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <initializer_list>

#include "./Platforms.h"
#include "./Helpers.h"
#include "./Logger.h"
#include "./HTTPClient.h"

#ifdef _WIN32
#include <windows.h>
#include <string>

std::string runCommandHidden(const std::string& command) {
    std::string result;
    HANDLE readPipe, writePipe;
    SECURITY_ATTRIBUTES sa = { sizeof(SECURITY_ATTRIBUTES), NULL, TRUE };
    if (!CreatePipe(&readPipe, &writePipe, &sa, 0)) return "";

    STARTUPINFOA si = {};
    PROCESS_INFORMATION pi = {};
    si.cb = sizeof(si);
    si.dwFlags |= STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.hStdOutput = writePipe;
    si.hStdError = writePipe;
    si.wShowWindow = SW_HIDE;

    std::string fullCommand = "cmd.exe /C " + command;

    if (CreateProcessA(NULL, &fullCommand[0], NULL, NULL, TRUE, CREATE_NO_WINDOW, NULL, NULL, &si, &pi)) {
        CloseHandle(writePipe);
        char buffer[128];
        DWORD bytesRead;
        while (ReadFile(readPipe, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0) {
            buffer[bytesRead] = '\0';
            result += buffer;
        }
        CloseHandle(readPipe);
        WaitForSingleObject(pi.hProcess, INFINITE);
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    } else {
        CloseHandle(readPipe);
        CloseHandle(writePipe);
    }

    return result;
}
#endif

#ifdef __linux__
// Reads the first non-empty file among paths (sysfs / /etc identifiers).
std::string readFirstAvailable(std::initializer_list<const char*> paths) {
    for (const char* path : paths) {
        std::ifstream file(path);
        std::string content;
        if (file && std::getline(file, content) && !content.empty()) return content;
    }
    return "";
}
#endif

namespace EpicaLib {
namespace Helpers {

juce::String thousandsAsK(float value, int decimals) {
  float roundedValue = std::round(value * 10.0f) / 10.0f;

  if (std::fmod(roundedValue, 1000) == 0) {
    return juce::String(round(roundedValue / 1000), 0) + juce::String("K");
  } else {
    return roundedValue < 1000
      ? juce::String(round(roundedValue), 0)
      : juce::String(roundedValue / 1000, decimals) + juce::String("K");
  }
}

int genRandomNumber(int options) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, options - 1);
    return dis(gen);
}

std::string getAuthFilePath(std::string fileName) {
    std::string epicaFolder = EpicaLib::Platforms::getEpicaFolder();
    std::string filePath = epicaFolder +
                          EpicaLib::Platforms::getPathSeparator() +
                          std::string(PLUGIN_SLUG) +
                          EpicaLib::Platforms::getPathSeparator() +
                          fileName;
    return filePath;
}

void removeAuthFile(std::string fileName) {
    std::string epicaFolder = EpicaLib::Platforms::getEpicaFolder();
    std::string filePath = epicaFolder
        + EpicaLib::Platforms::getPathSeparator()
        + std::string(PLUGIN_SLUG)
        + EpicaLib::Platforms::getPathSeparator()
        + fileName;
    EpicaLib::Platforms::removeFile(filePath);
}

void verifySession(std::string licenseId, std::string serialNumber) {
    EpicaLib::Logger::debug("executing verifySession thread...");

    juce::String sessionUrl = juce::String(std::string(AUTH_SERVER_URL) + "/api/auth-plugin-session");
    juce::String payload = "{\"licenseId\":\"" + licenseId + "\",\"serialNumber\":\"" + serialNumber + "\"}";

    EpicaLib::Logger::debug("thread url: " + sessionUrl.toStdString());
    EpicaLib::Logger::debug("thread AUTH payload: " + payload.toStdString());

    EpicaLib::HTTP::HTTPResponse response = EpicaLib::HTTP::POST(sessionUrl, payload);
    EpicaLib::Logger::debug("thread AUTH code: " + std::to_string(response.statusCode));

    // TODO: only remove local license if its invalid.
    // Avoid unexepected server errors or partially good responses.
    if (response.statusCode >= 400 && response.statusCode < 500) {
        EpicaLib::Logger::error("Failed to verify session due to client error");
        removeAuthFile("license");
    }
}

void verifyNFRSession(std::string licenseId, std::string serialNumber) {
    EpicaLib::Logger::debug("NFR: executing verifyNFRSession thread...");

    juce::String sessionUrl = std::string(std::string(AUTH_SERVER_URL) + "/api/auth-plugin-session");
    juce::String payload = "{\"licenseId\":\"" + licenseId + "\",\"serialNumber\":\"" + serialNumber + "\"}";

    EpicaLib::Logger::debug("NFR: thread url: " + sessionUrl.toStdString());
    EpicaLib::Logger::debug("NFR: thread AUTH payload: " + payload.toStdString());

    EpicaLib::HTTP::HTTPResponse response = EpicaLib::HTTP::POST(sessionUrl, payload);
    EpicaLib::Logger::debug("NFR: thread AUTH code: " + std::to_string(response.statusCode));

    // NOTE: only remove local license if its invalid.
    // Avoid unexepected server errors or partially good responses.
    EpicaLib::Logger::debug("NFR: compare: " + std::to_string(response.statusCode));
    if (response.statusCode >= 400 && response.statusCode < 500) {
        EpicaLib::Logger::error("Failed to verify NFR session due to client error");
        std::ofstream file(getAuthFilePath("nfrlicense"));
        // TODO: should be encrypted??
        file << "expired";
        file.close();
    }
}

bool createLogDirectories() {
    std::string epicaFolderPath = EpicaLib::Platforms::getEpicaFolder();
    EpicaLib::Logger::debug("attempting to create epicaFolderPath: " + epicaFolderPath);

    mode_t target_mode = 0777;
    if (!EpicaLib::Platforms::fileExists(epicaFolderPath)) {
        EpicaLib::Logger::debug("epicaFolderPath does not exist, attempting to create it");

        if (!EpicaLib::Platforms::createEpicaDir(epicaFolderPath, target_mode)) {
            EpicaLib::Logger::error("Failed to create epicaFolderPath: " + epicaFolderPath + " - Error: " + std::string(strerror(errno)));
            return false;
        }

        if (!EpicaLib::Platforms::changePermissions(epicaFolderPath, target_mode)) {
            EpicaLib::Logger::error("Failed to set permissions for epicaFolderPath: " + epicaFolderPath + " - Error: " + std::string(strerror(errno)));
            return false;
        }
    }

    std::string epicaPluginFolderPath = epicaFolderPath + EpicaLib::Platforms::getPathSeparator() + std::string(PLUGIN_SLUG);
    EpicaLib::Logger::debug("attempting to create epicaPluginFolderPath: " + epicaPluginFolderPath);

    if (!EpicaLib::Platforms::fileExists(epicaPluginFolderPath)) {
        EpicaLib::Logger::debug("epicaPluginFolderPath does not exist, attempting to create it");

        if (!EpicaLib::Platforms::createEpicaDir(epicaPluginFolderPath, target_mode)) {
            EpicaLib::Logger::error("Failed to create epicaPluginFolderPath: " + epicaPluginFolderPath + " - Error: " + std::string(strerror(errno)));
            return false;
        }

        if (!EpicaLib::Platforms::changePermissions(epicaPluginFolderPath, target_mode)) {
            EpicaLib::Logger::error("Failed to set permissions for epicaPluginFolderPath: " + epicaPluginFolderPath + " - Error: " + std::string(strerror(errno)));
            return false;
        }
    }

    EpicaLib::Logger::debug("epicaPluginFolderPath created successfully");
    return true;
}

bool isAlphanumeric(unsigned char c) {
    return std::isalnum(c);
}

std::string filterAlphanumeric(const std::string& input) {
    std::string result;
    std::copy_if(
      input.begin(),
      input.end(),
      std::back_inserter(result),
      isAlphanumeric
    );
    return result;
}

std::string getSerialNumber() {
    std::string result;

#ifdef _WIN32
    // Run PowerShell command without showing a new window
    result = runCommandHidden(
        "powershell -Command \"(Get-CimInstance Win32_BIOS | Select-Object -ExpandProperty SerialNumber)\""
    );
#elif defined(__linux__)
    // DMI serial / product_uuid are root-only on Linux; machine-id is
    // world-readable and stable for the lifetime of the OS install.
    result = readFirstAvailable({ "/etc/machine-id", "/var/lib/dbus/machine-id" });
#else
    const char * cmd = "system_profiler SPHardwareDataType | grep -iE 'Serial' | sed 's/Serial//i' | sed 's/number//i' | sed 's/system//i' | sed 's/morphed//i' | tr -d '():' | sed 's/^[ \\t]*//' | tr -d '\\n\\r'";

    std::array<char, 127> buffer;
    FILE* pipe = EpicaLib::Platforms::openProcess(cmd, "r");

    if (!pipe) return std::string("UNKNOWN");

    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }

    auto status = EpicaLib::Platforms::closeProcess(pipe);
    if (status == -2) return std::string("UNKNOWN");
#endif

    // Trim whitespace and newlines
    size_t start = result.find_first_not_of(" \n\r\t");
    size_t end = result.find_last_not_of(" \n\r\t");

    if (start != std::string::npos && end != std::string::npos) {
        result = result.substr(start, end - start + 1);
        std::string filtered = filterAlphanumeric(result);
        if (filtered.empty()) return std::string("UNKNOWN");
        return filtered;
    }

    result.clear(); // String is all whitespace
    return std::string("UNKNOWN");
}

std::string getComputerName() {
    std::string result;

#ifdef _WIN32
    // Run PowerShell command without showing a new window
    result = runCommandHidden(
        "powershell -Command \"(Get-WmiObject Win32_ComputerSystem).Manufacturer\""
    );
#elif defined(__linux__)
    result = readFirstAvailable({ "/sys/class/dmi/id/product_name", "/sys/class/dmi/id/sys_vendor" });
#else
    const char* cmd = "system_profiler SPHardwareDataType | grep -iE 'Name' | sed 's/Model//i' | sed 's/Name//i' | tr -d '():' | sed 's/^[ \t]*//' | tr -d '\n\r'";

    std::array<char, 127> buffer;
    FILE* pipe = EpicaLib::Platforms::openProcess(cmd, "r");

    if (!pipe) return std::string("UNKNOWN");

    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr) {
        result += buffer.data();
    }

    auto status = EpicaLib::Platforms::closeProcess(pipe);
    if (status == -2) return std::string("UNKNOWN");
#endif

    // Trim whitespace and newlines
    size_t start = result.find_first_not_of(" \n\r\t");
    size_t end = result.find_last_not_of(" \n\r\t");

    if (start != std::string::npos && end != std::string::npos) {
        result = result.substr(start, end - start + 1);
        std::string filtered = filterAlphanumeric(result);
        if (filtered.empty()) return std::string("UNKNOWN");
        return filtered;
    }

    result.clear(); // String is all whitespace
    return std::string("UNKNOWN");
}

juce::File getSettingsFile()
{
    return juce::File(EpicaLib::Platforms::getEpicaFolder())
               .getChildFile(PLUGIN_SLUG)
               .getChildFile("settings.json");
}

void saveSettingValue(const juce::String& key, int value)
{
    juce::File file = getSettingsFile();
    file.getParentDirectory().createDirectory();
    juce::var root = juce::JSON::parse(file.loadFileAsString());
    if (root.getDynamicObject() == nullptr)
        root = juce::var(new juce::DynamicObject());
    root.getDynamicObject()->setProperty(key, value);
    file.replaceWithText(juce::JSON::toString(root));
}

int loadSettingValue(const juce::String& key, int defaultValue)
{
    juce::File file = getSettingsFile();
    if (!file.existsAsFile()) return defaultValue;
    juce::var root = juce::JSON::parse(file.loadFileAsString());
    if (auto* obj = root.getDynamicObject())
        if (obj->hasProperty(key))
            return (int) obj->getProperty(key);
    return defaultValue;
}

} // namespace Helpers
} // namespace EpicaLib
