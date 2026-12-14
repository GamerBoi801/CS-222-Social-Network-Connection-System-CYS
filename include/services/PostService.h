#pragma once
// =====================================================================
//  Posts  -  creating, liking, feed, trending
//  Owner : P4
// =====================================================================
#include <string>
#include "services/AppState.h"

namespace Posts {

int  createPost(AppState& app, int authorId, const std::string& text);   // returns post id or -1
bool editPost(AppState& app, int userId, int postId, const std::string& newText);
bool deletePost(AppState& app, int userId, int postId);                  // author or admin only
bool likePost(AppState& app, int userId, int postId);
bool unlikePost(AppState& app, int userId, int postId);

void userPosts(const AppState& app, int userId, DynamicArray<int>& out);          // newest first
void buildFeed(const AppState& app, int userId, int limit, DynamicArray<int>& out); // friends' + own, newest first
void trending(const AppState& app, int k, DynamicArray<int>& out);                // most liked

} // namespace Posts
