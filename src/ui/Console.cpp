// Console helpers  -  Owner: P4
#include "ui/Console.h"
#include <iostream>
#include <limits>
#ifdef _WIN32
#include <windows.h>
#endif

namespace Console {

// TODO(P4): On Windows, enable ENABLE_VIRTUAL_TERMINAL_PROCESSING on the stdout handle
//           (GetStdHandle / GetConsoleMode / SetConsoleMode) so the colours work. No-op elsewhere.
void enableAnsiOnWindows() {
}

// TODO(P4): std::cout << "\033[2J\033[H";
void clearScreen() {
}

// TODO(P4): Boxed, coloured title, e.g.
//   ==============================
//         GIKI CONNECT  -  Feed
//   ==============================
void printHeader(const std::string& title) {
}

// TODO(P4): GREEN "✔ msg" + RESET
void printSuccess(const std::string& msg) {
}

// TODO(P4): RED "✘ msg" + RESET
void printError(const std::string& msg) {
}

// TODO(P4): CYAN "• msg" + RESET
void printInfo(const std::string& msg) {
}

// TODO(P4): Loop until the user types an int in [minVal, maxVal]. On bad input:
//           std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
//           Return a valid int. (Currently returns minVal so the program doesn't hang.)
int readInt(const std::string& prompt, int minVal, int maxVal) {
    return minVal;
}

// TODO(P4): Print prompt, std::getline, trim. (Careful mixing >> and getline: ignore the leftover '\n'.)
std::string readLine(const std::string& prompt) {
    return "";
}

// TODO(P4): Same as readLine (optional: hide input with termios on Linux / _getch on Windows).
std::string readPassword(const std::string& prompt) {
    return "";
}

// TODO(P4): Ask "(y/n)", return true for y/Y.
bool confirm(const std::string& prompt) {
    return false;
}

// TODO(P4): "Press Enter to continue..." and wait.
void pause() {
}

} // namespace Console
