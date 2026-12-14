// Posts  -  Owner: P4
#include "services/PostService.h"
#include "services/NotificationService.h"
#include "services/UndoManager.h"
#include "services/AuditLog.h"
#include "algo/Sorting.h"
#include "ds/MaxHeap.h"
#include "core/Utils.h"

namespace Posts {

// TODO(P4): Reject empty text or more than 280 chars. id = posts.size();
//           posts.pushBack(new Post(id, author, text, Utils::nowEpoch()));
//           author->postIds.pushFront(id) (newest first); Undo::record(CreatePost); AuditLog.
int createPost(AppState& app, int authorId, const std::string& text) {
    return -1;
}

// TODO(P4): Only the author can edit.
bool editPost(AppState& app, int userId, int postId, const std::string& newText) {
    return false;
}

// TODO(P4): Author or admin only. post->markDeleted(); author->postIds.remove(postId).
bool deletePost(AppState& app, int userId, int postId) {
    return false;
}

// TODO(P4): Can only like posts by friends or yourself. post->like(userId);
//           Notify the author (unless it's your own post); Undo::record(LikePost).
bool likePost(AppState& app, int userId, int postId) {
    return false;
}

// TODO(P4): post->unlike(userId).
bool unlikePost(AppState& app, int userId, int postId) {
    return false;
}

// TODO(P4): Walk user->postIds front->back (already newest first), skipping deleted ones.
// Complexity: O(p)
void userPosts(const AppState& app, int userId, DynamicArray<int>& out) {
}

// TODO(P4): Feed = own posts + every friend's posts, newest first, at most `limit`.
//   Simple version: collect all ids into one DynamicArray, then Sorting::mergeSort by timestamp desc.
//   Bonus (viva points): each user's postIds is ALREADY sorted, so k-way merge them with a
//   MaxHeap of (timestamp, postId, which list) -> O(N log k) instead of O(N log N).
void buildFeed(const AppState& app, int userId, int limit, DynamicArray<int>& out) {
}

// TODO(P4): Push every non-deleted post into a MaxHeap ordered by likeCount (ties: newer first),
//           then pop k. Complexity: O(n log n). (Bonus: a size-k min-heap gives O(n log k).)
void trending(const AppState& app, int k, DynamicArray<int>& out) {
}

} // namespace Posts
