// Storage  -  Owner: P2      (file formats are documented in include/services/Storage.h)
#include "services/Storage.h"
#include "services/Auth.h"
#include "core/Utils.h"
#include <fstream>

namespace Storage {

// TODO(P2): If dataDir/users.txt doesn't exist, return false.
//           Otherwise load IN THIS ORDER: users -> posts -> friendships -> requests.
bool loadAll(AppState& app) {
    return false;
}

// TODO(P2): saveUsers, savePosts, saveFriendships, saveRequests into app.dataDir.
//           Write to "<file>.tmp" first, then std::rename over the real file, so a crash
//           mid-save can't corrupt your data (mention this in the report).
bool saveAll(const AppState& app) {
    return false;
}

// TODO(P2): For each non-comment line: User::deserialize. Users can be missing (deleted ids),
//           so while users.size() < user->getId(): users.pushBack(nullptr) + graph.addVertex()
//           (then removeVertex that placeholder). Then add the user to users, graph,
//           usernameIndex, sortedUsers, usernameTrie and featuredUsers (if not banned).
bool loadUsers(AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): Post::deserialize each line, posts.pushBack, and if not deleted push its id
//           onto the author's postIds. Loading in id order means pushFront keeps newest first.
bool loadPosts(AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): Each line "u|v" -> graph.addEdge(u, v).
bool loadFriendships(AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): Each line -> enqueue a FriendRequest on the receiver's incomingRequests.
bool loadRequests(AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): Header comment line, then user->serialize() for every non-null user.
bool saveUsers(const AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): post->serialize() for every post (including deleted ones, so ids stay stable).
bool savePosts(const AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): For each vertex u and each friend v with u < v, write "u|v" (each edge once).
bool saveFriendships(const AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): For each user, forEach over incomingRequests -> "from|to|timestamp".
bool saveRequests(const AppState& app, const std::string& path) {
    return false;
}

// TODO(P2): First run: read dataDir/seed/users.csv -> Auth::registerUser for each,
//           then seed/friendships.csv -> graph.addEdge by username. Optionally create a few posts.
//           Finally saveAll(app).
bool seedDemoData(AppState& app) {
    return false;
}

} // namespace Storage
