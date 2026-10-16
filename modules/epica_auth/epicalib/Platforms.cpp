#include <string>
#include <fstream>

#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <io.h>
#include <stdio.h>
typedef int mode_t;
#else
#include <sys/stat.h>
#endif

#ifdef __linux__
#include <cstdlib>
#include <pwd.h>
#include <unistd.h>
#endif

#include <errno.h>
#include <cstdio>
#include <array>

#include "./Platforms.h"

namespace EpicaLib {
namespace Platforms {

#ifdef _WIN32
const std::string PATH_SEPARATOR = "\\";
#else
const std::string PATH_SEPARATOR = "/";
#endif

bool createEpicaDir(const std::string& path, mode_t mode) {
#ifdef _WIN32
    int result = _mkdir(path.c_str());
    return result != -1 || errno == EEXIST;
#else
#ifdef __linux__
    // The Linux data folder lives under the user's home (e.g. ~/.local/share),
    // whose parents may not exist yet on a fresh account: create them first.
    if (!juce::File(path).getParentDirectory().createDirectory()) return false;
#endif
    int result = mkdir(path.c_str(), mode);
    return result != -1 || errno == EEXIST;
#endif
}

bool changePermissions(const std::string& path, mode_t mode) {
#ifdef _WIN32
    return _chmod(path.c_str(), mode) != -1;
#else
    return chmod(path.c_str(), mode) != -1;
#endif
}

FILE* openProcess(const char* command, const char* mode) {
#ifdef _WIN32
    return _popen(command, mode);
#else
    return popen(command, mode);
#endif
}

int closeProcess(FILE* pipe) {
#ifdef _WIN32
    return _pclose(pipe);
#else
    return pclose(pipe);
#endif
}

bool fileExists(const std::string& path) {
#ifdef _WIN32
    DWORD attributes = GetFileAttributesA(path.c_str());
    return attributes != INVALID_FILE_ATTRIBUTES;
#else
    std::ifstream file(path);
    return file.good();
#endif
}

bool removeFile(const std::string& path) {
    return std::remove(path.c_str()) == 0;
}

const std::string& getPathSeparator() {
    return PATH_SEPARATOR;
}

std::string getEpicaFolder() {
#ifdef _WIN32
    return "C:\\ProgramData\\Epica Audio";
#elif defined(__linux__)
    // No writable system-wide location for a non-root plugin on Linux, so use
    // the per-user XDG data folder: $XDG_DATA_HOME, else ~/.local/share.
    const char* xdgDataHome = std::getenv("XDG_DATA_HOME");
    if (xdgDataHome != nullptr && xdgDataHome[0] == '/') {
        return std::string(xdgDataHome) + "/Epica Audio";
    }

    const char* home = std::getenv("HOME");
    if (home == nullptr || home[0] == '\0') {
        const passwd* pw = getpwuid(getuid());
        home = pw != nullptr ? pw->pw_dir : "/tmp";
    }
    return std::string(home) + "/.local/share/Epica Audio";
#else
    return "/Library/Application Support/Epica Audio";
#endif
}

} // namespace Platforms
} // namespace EpicaLib
