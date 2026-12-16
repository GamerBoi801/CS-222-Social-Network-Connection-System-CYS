// Undo  -  Owner: P4
#include "services/UndoManager.h"
#include "services/FriendService.h"
#include "services/PostService.h"
#include "services/AuditLog.h"
#include "core/Utils.h"

namespace Undo {

// Complexity: O(1)
void record(AppState& app, int userId, ActionType type, int targetId) {
    User* u = app.getUser(userId);
    if (u == nullptr) return;
    Action a;
    a.type      = type;
    a.targetId  = targetId;
    a.timestamp = Utils::nowEpoch();
    u->undoStack.push(a);
}

// Pops the newest action (LIFO) and reverses it. Graph/post functions are called
// DIRECTLY, never the service functions that would call Undo::record again.
// Complexity: O(deg) or O(likes), depending on the action
bool undoLast(AppState& app, int userId) {
    User* u = app.getUser(userId);
    if (u == nullptr || u->undoStack.empty()) return false;
    Action a = u->undoStack.pop();
    bool ok = false;
    std::string what;
    switch (a.type) {
        case ActionType::SendRequest:
            ok = Friends::cancelRequest(app, userId, a.targetId);   // cancelRequest doesn't record undo
            what = "SendRequest";
            break;
        case ActionType::AcceptRequest:
            ok = app.graph.removeEdge(userId, a.targetId);
            what = "AcceptRequest";
            break;
        case ActionType::Unfriend:
            ok = app.graph.addEdge(userId, a.targetId);
            what = "Unfriend";
            break;
        case ActionType::CreatePost: {
            Post* p = app.getPost(a.targetId);
            if (p != nullptr && p->getAuthorId() == userId) {
                p->markDeleted();
                u->postIds.remove(a.targetId);
                ok = true;
            }
            what = "CreatePost";
            break;
        }
        case ActionType::LikePost:
            ok = Posts::unlikePost(app, userId, a.targetId);        // unlikePost doesn't record undo
            what = "LikePost";
            break;
    }
    AuditLog::log(userId, "UNDO", what + " target=" + std::to_string(a.targetId) + (ok ? " ok" : " no-op"));
    return ok;
}

// Complexity: O(1)
bool peekLast(const AppState& app, int userId, Action& out) {
    User* u = app.getUser(userId);
    if (u == nullptr || u->undoStack.empty()) return false;
    out = u->undoStack.peek();
    return true;
}

} // namespace Undo
