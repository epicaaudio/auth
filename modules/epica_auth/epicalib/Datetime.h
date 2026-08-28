#pragma once

#include <string>
#include <ctime>

namespace EpicaLib {
namespace Datetime {
  std::time_t isoToEpoch(const std::string * isoDate);
  std::string epochToISO(std::time_t epoch);
  std::time_t epochNow();
  std::string isoNow();
} // namespace Datetime
} // namespace EpicaLib
