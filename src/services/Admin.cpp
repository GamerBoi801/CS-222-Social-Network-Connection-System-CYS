// Admin  -  Owner: P3
#include "services/Admin.h"
#include "services/AuditLog.h"
#include "algo/Sorting.h"
#include "algo/Searching.h"
#include "core/Utils.h"
#include <chrono>
#include <iostream>
#include <random>

namespace Admin {

// TODO(P3): sortedUsers.inorder([&](const std::string& name, const int& id){ out.pushBack(id); });
// Complexity: O(n)
void listUsersSorted(const AppState& app, DynamicArray<int>& out) {
}

// TODO(P3): Can't ban admins. setBanned(true); remove them from featuredUsers; AuditLog.
bool banUser(AppState& app, int userId) {
    return false;
}

// TODO(P3): setBanned(false), resetFailedLogins(), featuredUsers.insert; AuditLog.
bool unbanUser(AppState& app, int userId) {
    return false;
}

// TODO(P3): CASCADE so the AppState invariants hold:
//   graph.removeVertex, usernameIndex.remove, sortedUsers.remove, usernameTrie.remove,
//   featuredUsers.remove, mark all their posts deleted, remove their pending requests from
//   OTHER users' queues (removeIf), delete the User and set users[id] = nullptr. AuditLog.
// Complexity: O(V + E + P) worst case - write this in the report
bool deleteUser(AppState& app, int userId) {
    return false;
}

// TODO(P3): Fill NetworkStats using graph.connectedComponents, graph.mostConnected,
//           graph.isolatedVertices, edgeCount; averageFriends = 2E / activeUsers.
NetworkStats computeStats(const AppState& app) {
    return NetworkStats{};
}

// TODO(P3): Pretty-print the stats (use the most-connected user's username, not just the id).
void printStats(const NetworkStats& s, const AppState& app) {
}

// TODO(P3): Flag users with requestsSent >= 10 AND acceptance rate (accepted / sent) < 20%.
//           (Explain in the report: a typical spam/bot signal; the thresholds are tunable.)
void suspiciousAccounts(const AppState& app, DynamicArray<int>& out) {
}

// TODO(P3): Make n random ints. For EACH sort, copy the array, time it with
//           std::chrono::steady_clock, and print a table:
//             Algorithm | n | time (ms) | expected complexity
//           Also time binarySearch vs linearSearch on the sorted array.
//           Try n = 1000, 5000, 20000 and put the results in the report.
void runSortingBenchmark(int n) {
}

// TODO(P3): Build names[] (username or "deleted") and call graph.exportDot. AuditLog.
bool exportNetwork(const AppState& app, const std::string& dotPath) {
    return false;
}

} // namespace Admin
