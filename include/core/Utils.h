#pragma once
// =====================================================================
//  Small helpers used everywhere.
//  Owner : P2
// =====================================================================
#include <string>
#include "ds/DynamicArray.h"

namespace Utils {

long long   nowEpoch();                                   // seconds since 1970
std::string formatTime(long long epoch);                  // "2026-12-13 15:59"
std::string toLower(const std::string& s);
std::string trim(const std::string& s);
void        split(const std::string& line, char delim, DynamicArray<std::string>& out);
std::string escapeField(const std::string& s);            // make text safe to store with '|' delimiter
std::string unescapeField(const std::string& s);

} // namespace Utils
