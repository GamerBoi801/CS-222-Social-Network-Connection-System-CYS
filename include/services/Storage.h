#pragma once
// =====================================================================
//  Storage  -  load/save everything to text files in app.dataDir
//  Owner : P2
//  Covers: File Handling
//
//  Files (one record per line, fields separated by '|', lines starting with '#' are ignored):
//    users.txt        id|username|displayName|bio|city|hash|salt|isAdmin|isBanned|createdAt|failed|sent|accepted
//    posts.txt        id|authorId|timestamp|likeCount|deleted|likedBy(comma list)|text
//    friendships.txt  u|v                         (each edge ONCE, u < v)
//    requests.txt     fromId|toId|timestamp       (pending friend requests)
//  Seed (first run only):
//    seed/users.csv        username,displayName,password,city,isAdmin
//    seed/friendships.csv  username1,username2
// =====================================================================
#include <string>
#include "services/AppState.h"

namespace Storage {

bool loadAll(AppState& app);    // false if no saved data (then call seedDemoData)
bool saveAll(const AppState& app);

bool loadUsers(AppState& app, const std::string& path);
bool loadPosts(AppState& app, const std::string& path);
bool loadFriendships(AppState& app, const std::string& path);
bool loadRequests(AppState& app, const std::string& path);

bool saveUsers(const AppState& app, const std::string& path);
bool savePosts(const AppState& app, const std::string& path);
bool saveFriendships(const AppState& app, const std::string& path);
bool saveRequests(const AppState& app, const std::string& path);

bool seedDemoData(AppState& app);

} // namespace Storage
