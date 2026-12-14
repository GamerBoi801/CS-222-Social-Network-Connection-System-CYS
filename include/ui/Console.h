#pragma once
// =====================================================================
//  Console helpers: colours, headers, safe input
//  Owner : P4
// =====================================================================
#include <string>

namespace Console {

// ANSI colours (work on Linux/macOS and Windows 10+ terminals)
const char* const RESET  = "\033[0m";
const char* const BOLD   = "\033[1m";
const char* const RED    = "\033[31m";
const char* const GREEN  = "\033[32m";
const char* const YELLOW = "\033[33m";
const char* const BLUE   = "\033[34m";
const char* const CYAN   = "\033[36m";

void        enableAnsiOnWindows();
void        clearScreen();
void        printHeader(const std::string& title);
void        printSuccess(const std::string& msg);
void        printError(const std::string& msg);
void        printInfo(const std::string& msg);
int         readInt(const std::string& prompt, int minVal, int maxVal);
std::string readLine(const std::string& prompt);
std::string readPassword(const std::string& prompt);
bool        confirm(const std::string& prompt);
void        pause();

} // namespace Console
