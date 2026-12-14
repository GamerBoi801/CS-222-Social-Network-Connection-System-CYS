#pragma once
// =====================================================================
//  Post  -  a text post. post id == index in AppState::posts
//  Owner : P4
// =====================================================================
#include <string>
#include "ds/SinglyLinkedList.h"

class Post {
private:
    int         id;
    int         authorId;
    std::string text;
    long long   timestamp;
    int         likeCount;
    bool        deleted;     // soft delete keeps ids stable

public:
    SinglyLinkedList<int> likedBy;   // user ids who liked this post

    Post();
    Post(int id, int authorId, const std::string& text, long long timestamp);

    int                getId() const        { return id; }
    int                getAuthorId() const  { return authorId; }
    const std::string& getText() const      { return text; }
    long long          getTimestamp() const { return timestamp; }
    int                getLikeCount() const { return likeCount; }
    bool               isDeleted() const    { return deleted; }

    // ---- behaviour (src/core/Post.cpp) ----
    bool like(int userId);       // false if already liked
    bool unlike(int userId);     // false if not liked
    bool hasLiked(int userId) const;
    void edit(const std::string& newText);
    void markDeleted();
    void print(const std::string& authorName) const;

    // ---- persistence (one line in data/posts.txt) ----
    std::string  serialize() const;
    static Post* deserialize(const std::string& line);
};
