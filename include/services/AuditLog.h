#pragma once
// =====================================================================
//  AuditLog  -  append-only log of every important action (data/audit.log)
//  Owner : P4
//  Format: 2026-12-13 15:59 | user=3 | LOGIN | ok
// =====================================================================
#include <string>

namespace AuditLog {

void init(const std::string& path);
void log(int userId, const std::string& action, const std::string& details);
void printTail(int n);   // admin: show the last n lines

} // namespace AuditLog
