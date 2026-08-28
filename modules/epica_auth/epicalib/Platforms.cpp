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
#else
    return "/Library/Application Support/Epica Audio";
#endif
}

} // namespace Platforms
} // namespace EpicaLib
