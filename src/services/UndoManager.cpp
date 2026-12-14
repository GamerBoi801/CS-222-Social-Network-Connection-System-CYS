// Undo  -  Owner: P4
#include "services/UndoManager.h"
#include "services/FriendService.h"
#include "services/PostService.h"
#include "services/AuditLog.h"
#include "core/Utils.h"

namespace Undo {

// TODO(P4): user->undoStack.push(Action{type, targetId, Utils::nowEpoch()}).
void record(AppState& app, int userId, ActionType type, int targetId) {
}

// TODO(P4): Pop the last action and reverse it:
//   SendRequest   -> Friends::cancelRequest(app, userId, target)
//   AcceptRequest -> app.graph.removeEdge(userId, target)
//   Unfriend      -> app.graph.addEdge(userId, target)
//   CreatePost    -> mark the post deleted + remove it from postIds
//   LikePost      -> Posts::unlikePost(app, userId, target)
// IMPORTANT: call graph/post functions directly here, NOT the service functions that
// call Undo::record again, or "undo" pushes a new action onto the stack.
bool undoLast(AppState& app, int userId) {
    return false;
}

// TODO(P4): If the stack isn't empty, out = peek(), return true.
bool peekLast(const AppState& app, int userId, Action& out) {
    return false;
}

} // namespace Undo
