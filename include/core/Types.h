#pragma once
// =====================================================================
//  Shared plain data types. AGREED BY THE WHOLE TEAM ON DAY 1.
//  Don't change these without telling everyone: Storage, Undo and the UI all depend on them.
// =====================================================================
#include <string>

enum class NotificationType {
    FriendRequest,     // someone sent you a request
    RequestAccepted,   // someone accepted your request
    PostLiked,         // someone liked your post
    System             // admin / system message
};

struct Notification {
    NotificationType type = NotificationType::System;
    int         fromUserId = -1;
    int         refId      = -1;     // e.g. post id for PostLiked
    long long   timestamp  = 0;
    std::string text;
};

struct FriendRequest {
    int       fromUserId = -1;
    int       toUserId   = -1;
    long long timestamp  = 0;
};

// Things a user can undo (see services/UndoManager.h)
enum class ActionType {
    SendRequest,    // undo = cancel the request
    AcceptRequest,  // undo = unfriend
    Unfriend,       // undo = add the friendship back
    CreatePost,     // undo = delete the post
    LikePost        // undo = unlike
};

struct Action {
    ActionType type     = ActionType::SendRequest;
    int        targetId = -1;   // other user's id, or post id
    long long  timestamp = 0;
};

enum class LoginResult {
    Success,
    NoSuchUser,
    WrongPassword,
    LockedOut,
    Banned
};
