#pragma once

#include <string>
#include <fstream>

#ifdef _WIN32
#include <direct.h>
#include <io.h>
#include <stdio.h>
typedef int mode_t;
#else
#include <sys/stat.h>
#endif

namespace EpicaLib {
namespace Platforms {

bool createEpicaDir(const std::string& path, mode_t mode);
bool changePermissions(const std::string& path, mode_t mode);
std::string getEpicaFolder();
FILE* openProcess(const char* command, const char* mode);
int closeProcess(FILE* pipe);
bool fileExists(const std::string& path);
bool removeFile(const std::string& path);
const std::string& getPathSeparator();

} // namespace Platforms
} // namespace EpicaLib
