// Console helpers  -  Owner: P4
#include "ui/Console.h"
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#ifdef _WIN32
#include <windows.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace Console {

static std::string trimmed(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

// If stdin is closed (Ctrl+D / end of a piped script) we must not loop forever.
static void exitIfEof() {
    if (std::cin.eof()) {
        std::cout << "\n";
        throw std::runtime_error("input closed");
    }
}

void enableAnsiOnWindows() {
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (h != INVALID_HANDLE_VALUE && GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    SetConsoleOutputCP(CP_UTF8);   // so ♥ ┌ │ └ print correctly
#endif
}

void clearScreen() {
    std::cout << "\033[2J\033[H";
}

void printHeader(const std::string& title) {
    std::string line(40, '=');
    std::cout << "\n" << CYAN << line << "\n" << BOLD << "  GIKI CONNECT  -  " << title << RESET
              << "\n" << CYAN << line << RESET << "\n";
}

void printSuccess(const std::string& msg) { std::cout << GREEN  << "✔ " << msg << RESET << "\n"; }
void printError(const std::string& msg)   { std::cout << RED    << "✘ " << msg << RESET << "\n"; }
void printInfo(const std::string& msg)    { std::cout << CYAN   << "• " << msg << RESET << "\n"; }

// Reads a whole line and parses it, so stray text like "3abc" or "" is rejected
// and never leaves junk in the input buffer for the next prompt.
int readInt(const std::string& prompt, int minVal, int maxVal) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) { exitIfEof(); std::cin.clear(); continue; }
        line = trimmed(line);
        try {
            size_t used = 0;
            int v = std::stoi(line, &used);
            if (used == line.size() && v >= minVal && v <= maxVal) return v;
        } catch (...) { }
        printError("Please enter a number between " + std::to_string(minVal) + " and " + std::to_string(maxVal) + ".");
    }
}

// Every read in the app goes through getline, so there's never a leftover '\n' from >>.
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) exitIfEof();
    return trimmed(line);
}

// Hides typing on a real terminal (termios / _getch); falls back to readLine otherwise.
std::string readPassword(const std::string& prompt) {
#ifdef _WIN32
    return readLine(prompt);
#else
    if (!isatty(STDIN_FILENO)) return readLine(prompt);
    std::cout << prompt << std::flush;
    termios oldt;
    tcgetattr(STDIN_FILENO, &oldt);
    termios newt = oldt;
    newt.c_lflag &= ~ECHO;
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    std::string line;
    bool ok = (bool)std::getline(std::cin, line);
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    std::cout << "\n";
    if (!ok) exitIfEof();
    return trimmed(line);
#endif
}

bool confirm(const std::string& prompt) {
    std::string a = readLine(prompt + " (y/n): ");
    return !a.empty() && (a[0] == 'y' || a[0] == 'Y');
}

void pause() {
    std::cout << YELLOW << "Press Enter to continue..." << RESET;
    std::string dummy;
    if (!std::getline(std::cin, dummy)) exitIfEof();
}

} // namespace Console
