// Posts  -  Owner: P4
#include "services/PostService.h"
#include "services/NotificationService.h"
#include "services/UndoManager.h"
#include "services/AuditLog.h"
#include "algo/Sorting.h"
#include "ds/MaxHeap.h"
#include "core/Utils.h"

namespace Posts {

static const int MAX_LEN = 280;

static bool validText(const std::string& text) {
    std::string t = Utils::trim(text);
    return !t.empty() && (int)t.size() <= MAX_LEN;
}

// Complexity: O(1) amortised
int createPost(AppState& app, int authorId, const std::string& text) {
    User* author = app.getUser(authorId);
    if (author == nullptr || author->isBanned() || !validText(text)) return -1;
    int id = app.posts.size();
    app.posts.pushBack(new Post(id, authorId, Utils::trim(text), Utils::nowEpoch()));
    author->postIds.pushFront(id);                  // newest first
    Undo::record(app, authorId, ActionType::CreatePost, id);
    AuditLog::log(authorId, "CREATE_POST", "post=" + std::to_string(id));
    return id;
}

// Complexity: O(1)
bool editPost(AppState& app, int userId, int postId, const std::string& newText) {
    Post* p = app.getPost(postId);
    if (p == nullptr || p->getAuthorId() != userId || !validText(newText)) return false;
    p->edit(Utils::trim(newText));
    AuditLog::log(userId, "EDIT_POST", "post=" + std::to_string(postId));
    return true;
}

// Author or admin only.
// Complexity: O(p) (removing from the author's timeline)
bool deletePost(AppState& app, int userId, int postId) {
    Post* p = app.getPost(postId);
    User* u = app.getUser(userId);
    if (p == nullptr || u == nullptr) return false;
    if (p->getAuthorId() != userId && !u->isAdmin()) return false;
    p->markDeleted();
    User* author = app.getUser(p->getAuthorId());
    if (author != nullptr) author->postIds.remove(postId);
    AuditLog::log(userId, "DELETE_POST", "post=" + std::to_string(postId));
    return true;
}

// You can like your own posts and your friends' posts.
// Complexity: O(likes + deg)
bool likePost(AppState& app, int userId, int postId) {
    Post* p = app.getPost(postId);
    User* u = app.getUser(userId);
    if (p == nullptr || u == nullptr) return false;
    int author = p->getAuthorId();
    if (author != userId && !app.graph.areFriends(userId, author)) return false;
    if (!p->like(userId)) return false;
    if (author != userId)
        Notify::push(app, author, NotificationType::PostLiked, userId, postId,
                     "@" + u->getUsername() + " liked your post #" + std::to_string(postId));
    Undo::record(app, userId, ActionType::LikePost, postId);
    AuditLog::log(userId, "LIKE", "post=" + std::to_string(postId));
    return true;
}

// Complexity: O(likes)
bool unlikePost(AppState& app, int userId, int postId) {
    Post* p = app.getPost(postId);
    if (p == nullptr || !p->unlike(userId)) return false;
    AuditLog::log(userId, "UNLIKE", "post=" + std::to_string(postId));
    return true;
}

// postIds is already newest-first.
// Complexity: O(p)
void userPosts(const AppState& app, int userId, DynamicArray<int>& out) {
    out.clear();
    User* u = app.getUser(userId);
    if (u == nullptr) return;
    u->postIds.forEach([&](const int& id) { if (app.getPost(id) != nullptr) out.pushBack(id); });
}

namespace {
// One entry per timeline in the k-way merge: the timeline's current node.
struct FeedCursor {
    long long                        timestamp;
    int                              postId;
    DoublyLinkedList<int>::Node*     node;
};
struct FeedLess {   // lower priority = older (ties: smaller id is older)
    bool operator()(const FeedCursor& a, const FeedCursor& b) const {
        if (a.timestamp != b.timestamp) return a.timestamp < b.timestamp;
        return a.postId < b.postId;
    }
};
}

// Feed = own posts + friends' posts, newest first, at most `limit`.
// Each user's postIds is ALREADY newest-first, so instead of collecting everything and
// sorting (O(N log N)) we k-way merge the k timelines with a MaxHeap holding one
// cursor per timeline: pop the newest, push that timeline's next post.
// Complexity: O(k + limit * log k), k = friends + 1
void buildFeed(const AppState& app, int userId, int limit, DynamicArray<int>& out) {
    out.clear();
    User* me = app.getUser(userId);
    if (me == nullptr || limit <= 0) return;

    MaxHeap<FeedCursor, FeedLess> heap;
    auto addTimeline = [&](int uid) {
        User* u = app.getUser(uid);
        if (u == nullptr || u->isBanned()) return;
        DoublyLinkedList<int>::Node* n = u->postIds.getHead();
        if (n != nullptr) heap.push(FeedCursor{app.posts[n->data]->getTimestamp(), n->data, n});
    };
    addTimeline(userId);
    const SinglyLinkedList<int>* friends = app.graph.neighbors(userId);
    if (friends) friends->forEach([&](const int& f) { addTimeline(f); });

    while (!heap.empty() && out.size() < limit) {
        FeedCursor c = heap.pop();
        if (app.getPost(c.postId) != nullptr) out.pushBack(c.postId);
        DoublyLinkedList<int>::Node* next = c.node->next;
        if (next != nullptr) heap.push(FeedCursor{app.posts[next->data]->getTimestamp(), next->data, next});
    }
}

namespace {
struct LikeEntry { int likes; long long ts; int id; };
struct LikeLess {   // fewer likes = lower priority; ties: older = lower
    bool operator()(const LikeEntry& a, const LikeEntry& b) const {
        if (a.likes != b.likes) return a.likes < b.likes;
        if (a.ts != b.ts) return a.ts < b.ts;
        return a.id < b.id;
    }
};
}

// Most-liked posts.
// Complexity: O(n log n) to build the heap + O(k log n) to pop
void trending(const AppState& app, int k, DynamicArray<int>& out) {
    out.clear();
    MaxHeap<LikeEntry, LikeLess> heap;
    for (int i = 0; i < app.posts.size(); i++) {
        Post* p = app.getPost(i);
        if (p == nullptr) continue;
        User* a = app.getUser(p->getAuthorId());
        if (a == nullptr || a->isBanned()) continue;
        heap.push(LikeEntry{p->getLikeCount(), p->getTimestamp(), i});
    }
    while (!heap.empty() && out.size() < k) out.pushBack(heap.pop().id);
}

} // namespace Posts
