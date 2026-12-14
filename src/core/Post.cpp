// Post  -  Owner: P4
#include "core/Post.h"
#include "core/Utils.h"
#include <iostream>

Post::Post() : id(-1), authorId(-1), timestamp(0), likeCount(0), deleted(false) {}

Post::Post(int id, int authorId, const std::string& text, long long timestamp)
    : id(id), authorId(authorId), text(text), timestamp(timestamp), likeCount(0), deleted(false) {}

// TODO(P4): If hasLiked(userId) return false. Otherwise likedBy.pushFront(userId), likeCount++.
// Complexity: O(L), where L = number of likes (because of hasLiked)
bool Post::like(int userId) {
    return false;
}

// TODO(P4): likedBy.remove(userId); if removed, likeCount--.
bool Post::unlike(int userId) {
    return false;
}

// TODO(P4): return likedBy.contains(userId).
bool Post::hasLiked(int userId) const {
    return false;
}

// TODO(P4): Replace text.
void Post::edit(const std::string& newText) {
}

// TODO(P4): deleted = true.
void Post::markDeleted() {
}

// TODO(P4): Print something like:
//   ┌ Ali Khan · 2026-12-13 15:59 · #12
//   │ Just finished my DSA project!
//   └ ♥ 4
void Post::print(const std::string& authorName) const {
}

// TODO(P4): posts.txt line: id|authorId|timestamp|likeCount|deleted|likedBy|text
//           likedBy as a comma list "3,7,9" (empty string if no likes). Escape the text.
std::string Post::serialize() const {
    return "";
}

// TODO(P4): Reverse of serialize. Split likedBy on ',' and like() each id.
//           Return nullptr on a bad line.
Post* Post::deserialize(const std::string& line) {
    return nullptr;
}
