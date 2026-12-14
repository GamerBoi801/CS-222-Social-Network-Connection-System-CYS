// Utils  -  Owner: P2
#include "core/Utils.h"
#include <ctime>

namespace Utils {

// TODO(P2): return (long long)std::time(nullptr);
long long nowEpoch() {
    return 0;
}

// TODO(P2): Use std::localtime + std::strftime with "%Y-%m-%d %H:%M".
std::string formatTime(long long epoch) {
    return "";
}

// TODO(P2): Return a lowercase copy (std::tolower on each char).
std::string toLower(const std::string& s) {
    return s;
}

// TODO(P2): Remove leading/trailing spaces, tabs, \r and \n (Windows line endings!).
std::string trim(const std::string& s) {
    return s;
}

// TODO(P2): Split `line` on `delim` into `out` (clear `out` first). Keep empty fields:
//           "a||b" -> ["a", "", "b"]. Needed so empty bios don't shift the columns.
// Complexity: O(length)
void split(const std::string& line, char delim, DynamicArray<std::string>& out) {
}

// TODO(P2): Replace '\\' -> "\\\\", '|' -> "\\p", '\n' -> "\\n" so user text can't break the file format.
std::string escapeField(const std::string& s) {
    return s;
}

// TODO(P2): Reverse of escapeField.
std::string unescapeField(const std::string& s) {
    return s;
}

} // namespace Utils
