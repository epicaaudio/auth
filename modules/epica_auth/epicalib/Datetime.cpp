#include <string>
#include <chrono>
#include <iomanip>
#include <ctime>
#include <sstream>
#include <cstdlib>
#include <locale>
#include "./Datetime.h"

namespace EpicaLib {
namespace Datetime {

std::time_t isoToEpoch(const std::string * isoDate) {
  std::tm tm = {};
  std::istringstream iss(*isoDate);
  iss.imbue(std::locale("C"));
  iss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");
  return std::mktime(&tm);
}

std::string epochToISO(std::time_t epoch) {
  std::tm * utcTime = std::gmtime(&epoch);
  std::ostringstream oss;
  oss << std::put_time(utcTime, "%FT%H:%M:%SZ");
  return oss.str();
}

std::time_t epochNow() {
  std::time_t time = std::chrono::system_clock::to_time_t(
      std::chrono::system_clock::now());
  std::tm * timeInfo = std::gmtime(&time);
  return std::mktime(timeInfo);
}

std::string isoNow() {
  std::time_t time = std::chrono::system_clock::to_time_t(
      std::chrono::system_clock::now());
  std::tm * timeInfo = std::localtime(&time);
  return epochToISO(std::mktime(timeInfo));
}

} // namespace Datetime
} // namespace EpicaLib
