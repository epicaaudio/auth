#include <iostream>
#include <fstream>
#include "./Datetime.h"
#include "./Platforms.h"
#include "./Logger.h"

namespace EpicaLib {
namespace Logger {
  void _log(std::string level, std::string content) {
    std::string epicaFolder = EpicaLib::Platforms::getEpicaFolder();
    std::string pathSep = EpicaLib::Platforms::getPathSeparator();
    std::string logDir = epicaFolder + pathSep + std::string(PLUGIN_SLUG);
    std::string logPath = epicaFolder + pathSep + std::string(PLUGIN_SLUG) + pathSep + "runtime.log";

    EpicaLib::Platforms::createEpicaDir(logDir, 0755);

    std::ofstream logfile(logPath, std::ios::app);
    logfile << EpicaLib::Datetime::isoNow() << " - " << level << " - " << content << std::endl;
    logfile.close();
  }

  void info(std::string content) {
    _log("INFO", content);
  }

  void warning(std::string content) {
    _log("WARNING", content);
  }

  void error(std::string content) {
    _log("ERROR", content);
  }

  void debug(std::string content) {
  #ifdef DEBUG_ENABLED
    _log("DEBUG", content);
  #endif
  }
} // namespace Logger
} // namespace EpicaLib
