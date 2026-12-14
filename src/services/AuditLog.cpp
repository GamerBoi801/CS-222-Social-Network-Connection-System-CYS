// AuditLog  -  Owner: P4
#include "services/AuditLog.h"
#include "ds/LinkedQueue.h"
#include "core/Utils.h"
#include <fstream>
#include <iostream>

namespace AuditLog {

static std::string logPath = "data/audit.log";

// TODO(P4): Store the path.
void init(const std::string& path) {
}

// TODO(P4): Open logPath with std::ios::app and write:
//           "<Utils::formatTime(now)> | user=<id> | <ACTION> | <details>\n"
//           Never open it in truncate mode: append-only is the point of an audit log.
void log(int userId, const std::string& action, const std::string& details) {
}

// TODO(P4): Read the file line by line into a LinkedQueue<std::string>. Whenever the size
//           exceeds n, dequeue the oldest line. Then print what's left (the last n lines in O(n) memory).
void printTail(int n) {
}

} // namespace AuditLog
