#pragma once
// =====================================================================
//  Admin  -  moderation, statistics, benchmark
//  Owner : P3
// =====================================================================
#include "services/AppState.h"

namespace Admin {

struct NetworkStats {
    int    totalUsers = 0;
    int    activeUsers = 0;
    int    bannedUsers = 0;
    int    totalFriendships = 0;
    int    totalPosts = 0;
    int    communities = 0;        // connected components
    int    mostConnectedId = -1;
    int    isolatedCount = 0;
    double averageFriends = 0.0;
};

void         listUsersSorted(const AppState& app, DynamicArray<int>& out);   // AVL in-order
bool         banUser(AppState& app, int userId);
bool         unbanUser(AppState& app, int userId);
bool         deleteUser(AppState& app, int userId);    // cascades through every structure
NetworkStats computeStats(const AppState& app);
void         printStats(const NetworkStats& s, const AppState& app);
void         suspiciousAccounts(const AppState& app, DynamicArray<int>& out);
void         runSortingBenchmark(int n);               // times all 4 sorts on n random ints
bool         exportNetwork(const AppState& app, const std::string& dotPath);

} // namespace Admin
