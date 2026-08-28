#pragma once

#include <string>

namespace EpicaLib {
namespace Logger {
  void info(std::string content);
  void warning(std::string content);
  void error(std::string content);
  void debug(std::string content);
} // namespace Logger
} // namespace EpicaLib
