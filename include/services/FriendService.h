#pragma once
// =====================================================================
//  Friends  -  friend requests + everything that touches the graph
//  Owner : P1
// =====================================================================
#include "services/AppState.h"

namespace Friends {

bool sendRequest(AppState& app, int fromId, int toId);
bool hasPendingRequest(const AppState& app, int fromId, int toId);
bool cancelRequest(AppState& app, int fromId, int toId);       // used by undo
bool respondToNextRequest(AppState& app, int userId, bool accept);
bool unfriend(AppState& app, int userId, int friendId);

void listFriends(const AppState& app, int userId, DynamicArray<int>& out);   // sorted by username
void mutualFriends(const AppState& app, int a, int b, DynamicArray<int>& out);
void suggestions(const AppState& app, int userId, int k, DynamicArray<int>& out, DynamicArray<int>& mutualCounts);
bool connectionPath(const AppState& app, int fromId, int toId, DynamicArray<int>& path);

} // namespace Friends
