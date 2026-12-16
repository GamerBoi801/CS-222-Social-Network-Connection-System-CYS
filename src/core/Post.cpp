// Post  -  Owner: P4
#include "core/Post.h"
#include "core/Utils.h"
#include <iostream>

Post::Post() : id(-1), authorId(-1), timestamp(0), likeCount(0), deleted(false) {}

Post::Post(int id, int authorId, const std::string& text, long long timestamp)
    : id(id), authorId(authorId), text(text), timestamp(timestamp), likeCount(0), deleted(false) {}

// One like per user.
// Complexity: O(L), where L = number of likes (because of hasLiked)
bool Post::like(int userId) {
    if (hasLiked(userId)) return false;
    likedBy.pushFront(userId);
    likeCount++;
    return true;
}

// Complexity: O(L)
bool Post::unlike(int userId) {
    if (!likedBy.remove(userId)) return false;
    likeCount--;
    return true;
}

// Complexity: O(L)
bool Post::hasLiked(int userId) const {
    return likedBy.contains(userId);
}

// Complexity: O(1)
void Post::edit(const std::string& newText) {
    text = newText;
}

// Soft delete: the slot stays so post id == index keeps holding.
// Complexity: O(1)
void Post::markDeleted() {
    deleted = true;
}

//   ┌ Ali Khan · 2026-12-13 15:59 · #12
//   │ Just finished my DSA project!
//   └ ♥ 4
void Post::print(const std::string& authorName) const {
    std::cout << "\033[36m┌\033[0m \033[1m" << authorName << "\033[0m · "
              << Utils::formatTime(timestamp) << " · #" << id << "\n";
    std::cout << "\033[36m│\033[0m ";
    for (char c : text) {
        std::cout << c;
        if (c == '\n') std::cout << "\033[36m│\033[0m ";
    }
    std::cout << "\n\033[36m└\033[0m \033[31m♥\033[0m " << likeCount << "\n";
}

// posts.txt line: id|authorId|timestamp|likeCount|deleted|likedBy|text
// Text is last and escaped, so it can never shift the other columns.
// Complexity: O(L + text length)
std::string Post::serialize() const {
    std::string likes;
    likedBy.forEach([&](const int& u) {
        if (!likes.empty()) likes += ",";
        likes += std::to_string(u);
    });
    return std::to_string(id) + "|" + std::to_string(authorId) + "|" + std::to_string(timestamp) + "|" +
           std::to_string(likeCount) + "|" + (deleted ? "1" : "0") + "|" + likes + "|" +
           Utils::escapeField(text);
}

// Reverse of serialize. likeCount is rebuilt from the likedBy list, so the two can't disagree.
// Complexity: O(line length + L^2) (like() checks duplicates)
Post* Post::deserialize(const std::string& line) {
    DynamicArray<std::string> f;
    Utils::split(line, '|', f);
    if (f.size() != 7) return nullptr;
    Post* p = nullptr;
    try {
        p = new Post(std::stoi(f[0]), std::stoi(f[1]), Utils::unescapeField(f[6]), std::stoll(f[2]));
        if (f[4] == "1") p->deleted = true;
        if (!f[5].empty()) {
            DynamicArray<std::string> ids;
            Utils::split(f[5], ',', ids);
            // like() uses pushFront, so walk backwards to keep the saved order
            for (int i = ids.size() - 1; i >= 0; i--) p->like(std::stoi(ids[i]));
        }
    } catch (...) {
        delete p;
        return nullptr;
    }
    return p;
}
