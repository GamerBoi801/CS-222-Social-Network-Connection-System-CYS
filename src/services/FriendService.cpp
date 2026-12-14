// Friends  -  Owner: P1
#include "services/FriendService.h"
#include "services/NotificationService.h"
#include "services/UndoManager.h"
#include "services/AuditLog.h"
#include "algo/Sorting.h"
#include "core/Utils.h"

namespace Friends {

// TODO(P1): Reject: same user, invalid/banned users, already friends, already pending
//           (either direction; if `to` already requested `from`, you could auto-accept).
//           Enqueue a FriendRequest into to's incomingRequests, incrementRequestsSent() on from,
//           Notify::push(... FriendRequest ...), Undo::record(from, SendRequest, to), AuditLog.
bool sendRequest(AppState& app, int fromId, int toId) {
    return false;
}

// TODO(P1): Walk toId's incomingRequests (forEach) looking for fromId.
// Complexity: O(pending requests)
bool hasPendingRequest(const AppState& app, int fromId, int toId) {
    return false;
}

// TODO(P1): incomingRequests.removeIf(request.fromUserId == fromId) on toId.
bool cancelRequest(AppState& app, int fromId, int toId) {
    return false;
}

// TODO(P1): FIFO: dequeue the OLDEST request of userId.
//           accept -> graph.addEdge, incrementRequestsAccepted() on the sender,
//                     Notify sender (RequestAccepted), Undo::record(userId, AcceptRequest, sender).
//           reject -> just drop it. AuditLog both. Return false if there were no requests.
bool respondToNextRequest(AppState& app, int userId, bool accept) {
    return false;
}

// TODO(P1): graph.removeEdge; Undo::record(userId, Unfriend, friendId); AuditLog.
bool unfriend(AppState& app, int userId, int friendId) {
    return false;
}

// TODO(P1): Copy neighbors into `out`, then Sorting::mergeSort by username (alphabetical).
// Complexity: O(d log d)
void listFriends(const AppState& app, int userId, DynamicArray<int>& out) {
}

// TODO(P1): Thin wrapper over graph.mutualFriends (validate ids first).
void mutualFriends(const AppState& app, int a, int b, DynamicArray<int>& out) {
}

// TODO(P1): Wrapper over graph.suggestFriends, skipping banned users.
void suggestions(const AppState& app, int userId, int k, DynamicArray<int>& out, DynamicArray<int>& mutualCounts) {
}

// TODO(P1): Wrapper over graph.shortestPath.
bool connectionPath(const AppState& app, int fromId, int toId, DynamicArray<int>& path) {
    return false;
}

} // namespace Friends
