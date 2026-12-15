// Utils  -  Owner: P2
#include "core/Utils.h"
#include <ctime>
#include <cctype>

namespace Utils {

// Seconds since 1970-01-01 (Unix epoch). Stored as long long so it survives 2038.
// Complexity: O(1)
long long nowEpoch() {
    return (long long)std::time(nullptr);
}

// "2026-12-13 15:59" in local time.
// Complexity: O(1)
std::string formatTime(long long epoch) {
    std::time_t t = (std::time_t)epoch;
    std::tm* local = std::localtime(&t);
    if (local == nullptr) return "unknown time";
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", local);
    return std::string(buf);
}

// Lowercase copy. The cast to unsigned char avoids undefined behaviour for chars < 0.
// Complexity: O(L)
std::string toLower(const std::string& s) {
    std::string r = s;
    for (int i = 0; i < (int)r.size(); i++) r[i] = (char)std::tolower((unsigned char)r[i]);
    return r;
}

static bool isSpaceChar(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// Strip leading/trailing spaces, tabs, \r and \n (Windows files end lines with "\r\n").
// Complexity: O(L)
std::string trim(const std::string& s) {
    int start = 0, end = (int)s.size() - 1;
    while (start <= end && isSpaceChar(s[start])) start++;
    while (end >= start && isSpaceChar(s[end]))   end--;
    return s.substr(start, end - start + 1);
}

// Split on `delim`, KEEPING empty fields: "a||b" -> ["a", "", "b"].
// That matters because an empty bio must still occupy its column.
// Complexity: O(length)
void split(const std::string& line, char delim, DynamicArray<std::string>& out) {
    out.clear();
    std::string current;
    for (char c : line) {
        if (c == delim) {
            out.pushBack(current);
            current.clear();
        } else {
            current += c;
        }
    }
    out.pushBack(current);   // last field (also makes "" -> [""])
}

// '\' -> "\\", '|' -> "\p", newline -> "\n". Backslash is escaped FIRST-class too,
// otherwise text that literally contains "\p" couldn't be told apart from an escaped '|'.
// Complexity: O(L)
std::string escapeField(const std::string& s) {
    std::string r;
    for (char c : s) {
        if      (c == '\\') r += "\\\\";
        else if (c == '|')  r += "\\p";
        else if (c == '\n') r += "\\n";
        else if (c == '\r') continue;          // drop stray CRs
        else                r += c;
    }
    return r;
}

// Reverse of escapeField.
// Complexity: O(L)
std::string unescapeField(const std::string& s) {
    std::string r;
    for (int i = 0; i < (int)s.size(); i++) {
        if (s[i] == '\\' && i + 1 < (int)s.size()) {
            char n = s[++i];
            if      (n == 'p')  r += '|';
            else if (n == 'n')  r += '\n';
            else if (n == '\\') r += '\\';
            else { r += '\\'; r += n; }        // unknown escape: keep as-is
        } else {
            r += s[i];
        }
    }
    return r;
}

} // namespace Utils
