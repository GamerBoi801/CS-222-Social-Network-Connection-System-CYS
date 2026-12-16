// AuditLog  -  Owner: P4
#include "services/AuditLog.h"
#include "ds/LinkedQueue.h"
#include "core/Utils.h"
#include <fstream>
#include <iostream>

namespace AuditLog {

static std::string logPath = "data/audit.log";

void init(const std::string& path) {
    logPath = path;
}

// Opened in append mode every time: an audit log must never be truncated.
// Complexity: O(1)
void log(int userId, const std::string& action, const std::string& details) {
    std::ofstream out(logPath, std::ios::app);
    if (!out) return;
    std::string clean = details;
    for (char& c : clean) if (c == '\n' || c == '\r') c = ' ';   // one entry = one line
    out << Utils::formatTime(Utils::nowEpoch()) << " | user=" << userId << " | " << action << " | " << clean << "\n";
}

// Sliding window: the queue never holds more than n lines, so memory is O(n)
// no matter how big the log file is.
// Complexity: O(lines in file) time, O(n) memory
void printTail(int n) {
    std::ifstream in(logPath);
    if (!in) { std::cout << "  (audit log is empty)\n"; return; }
    LinkedQueue<std::string> window;
    std::string line;
    while (std::getline(in, line)) {
        window.enqueue(line);
        if (window.size() > n) window.dequeue();
    }
    if (window.empty()) std::cout << "  (audit log is empty)\n";
    window.forEach([](const std::string& l) { std::cout << "  " << l << "\n"; });
}

} // namespace AuditLog
