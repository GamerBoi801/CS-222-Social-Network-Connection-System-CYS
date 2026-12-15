// Storage  -  Owner: P2      (file formats are documented in include/services/Storage.h)
#include "services/Storage.h"
#include "services/Auth.h"
#include "core/Utils.h"
#include <cstdio>
#include <fstream>
#include <string>

namespace Storage {

// ---- small private helpers -------------------------------------------------

static std::string pathIn(const AppState& app, const std::string& file) {
    return app.dataDir + "/" + file;
}

static bool fileExists(const std::string& path) {
    std::ifstream f(path);
    return f.good();
}

// Lines that are empty or start with '#' are comments.
static bool isSkippable(const std::string& line) {
    return line.empty() || line[0] == '#';
}

// Safe save: write everything to "<path>.tmp", then rename it over the real file.
// If the program crashes mid-write only the .tmp is damaged; the old data survives.
static bool commitTmp(const std::string& path) {
    std::string tmp = path + ".tmp";
    std::remove(path.c_str());                 // Windows' rename fails if the target exists
    return std::rename(tmp.c_str(), path.c_str()) == 0;
}

// ---- top level -------------------------------------------------------------

// Load order matters: posts need their authors, friendships need vertices,
// requests need both users.
// Complexity: O(total lines)
bool loadAll(AppState& app) {
    std::string usersPath = pathIn(app, "users.txt");
    if (!fileExists(usersPath)) return false;
    if (!loadUsers(app, usersPath)) return false;
    loadPosts(app, pathIn(app, "posts.txt"));             // these files may legitimately be missing
    loadFriendships(app, pathIn(app, "friendships.txt"));
    loadRequests(app, pathIn(app, "requests.txt"));
    return true;
}

// Complexity: O(U + P + E + R)
bool saveAll(const AppState& app) {
    bool ok = true;
    ok = saveUsers(app, pathIn(app, "users.txt"))             && ok;
    ok = savePosts(app, pathIn(app, "posts.txt"))             && ok;
    ok = saveFriendships(app, pathIn(app, "friendships.txt")) && ok;
    ok = saveRequests(app, pathIn(app, "requests.txt"))       && ok;
    return ok;
}

// ---- loading ---------------------------------------------------------------

// Ids of deleted users are gaps in the file. To keep "user id == index == vertex id"
// we fill each gap with a nullptr user and an inactive (removed) vertex.
// Complexity: O(U * L)
bool loadUsers(AppState& app, const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        line = Utils::trim(line);
        if (isSkippable(line)) continue;
        User* u = User::deserialize(line);
        if (u == nullptr) continue;                       // corrupt line: skip, don't crash
        int id = u->getId();
        if (id < app.users.size() || app.usernameIndex.contains(u->getUsername())) {
            delete u;                                     // duplicate id or username: ignore
            continue;
        }
        while (app.users.size() < id) {                   // placeholders for deleted ids
            app.users.pushBack(nullptr);
            int v = app.graph.addVertex();
            app.graph.removeVertex(v);
        }
        app.users.pushBack(u);
        app.graph.addVertex();
        app.usernameIndex.put(u->getUsername(), id);
        app.sortedUsers.insert(u->getUsername(), id);
        app.usernameTrie.insert(u->getUsername());
        if (!u->isBanned()) app.featuredUsers.insert(id);
    }
    return true;
}

// Posts are saved in id order (= oldest first), so pushFront onto postIds
// leaves the newest post at the front, exactly like createPost does.
// Complexity: O(P * L)
bool loadPosts(AppState& app, const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    while (std::getline(in, line)) {
        line = Utils::trim(line);
        if (isSkippable(line)) continue;
        Post* p = Post::deserialize(line);
        if (p == nullptr) continue;
        if (p->getId() != app.posts.size()) { delete p; continue; }   // keep post id == index
        app.posts.pushBack(p);
        User* author = app.getUser(p->getAuthorId());
        if (!p->isDeleted() && author != nullptr) author->postIds.pushFront(p->getId());
    }
    return true;
}

// Complexity: O(E * d) because addEdge checks for duplicates
bool loadFriendships(AppState& app, const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    DynamicArray<std::string> f;
    while (std::getline(in, line)) {
        line = Utils::trim(line);
        if (isSkippable(line)) continue;
        Utils::split(line, '|', f);
        if (f.size() != 2) continue;
        try {
            app.graph.addEdge(std::stoi(f[0]), std::stoi(f[1]));   // rejects invalid ids itself
        } catch (...) { /* bad number: skip line */ }
    }
    return true;
}

// Complexity: O(R)
bool loadRequests(AppState& app, const std::string& path) {
    std::ifstream in(path);
    if (!in) return false;
    std::string line;
    DynamicArray<std::string> f;
    while (std::getline(in, line)) {
        line = Utils::trim(line);
        if (isSkippable(line)) continue;
        Utils::split(line, '|', f);
        if (f.size() != 3) continue;
        try {
            FriendRequest r;
            r.fromUserId = std::stoi(f[0]);
            r.toUserId   = std::stoi(f[1]);
            r.timestamp  = std::stoll(f[2]);
            User* to = app.getUser(r.toUserId);
            if (to != nullptr && app.getUser(r.fromUserId) != nullptr) to->incomingRequests.enqueue(r);
        } catch (...) { }
    }
    return true;
}

// ---- saving ----------------------------------------------------------------

// Complexity: O(U)
bool saveUsers(const AppState& app, const std::string& path) {
    {
        std::ofstream out(path + ".tmp");
        if (!out) return false;
        out << "# id|username|displayName|bio|city|hash|salt|isAdmin|isBanned|createdAt|failed|sent|accepted\n";
        for (int i = 0; i < app.users.size(); i++)
            if (app.users[i] != nullptr) out << app.users[i]->serialize() << "\n";
        if (!out) return false;
    }   // the ofstream closes (and flushes) here, before the rename
    return commitTmp(path);
}

// Deleted posts are saved too, so post ids stay equal to their index.
// Complexity: O(P + total likes)
bool savePosts(const AppState& app, const std::string& path) {
    {
        std::ofstream out(path + ".tmp");
        if (!out) return false;
        out << "# id|authorId|timestamp|likeCount|deleted|likedBy|text\n";
        for (int i = 0; i < app.posts.size(); i++)
            if (app.posts[i] != nullptr) out << app.posts[i]->serialize() << "\n";
        if (!out) return false;
    }
    return commitTmp(path);
}

// Each undirected edge lives in two adjacency lists; writing only u < v stores it once.
// Complexity: O(V + E)
bool saveFriendships(const AppState& app, const std::string& path) {
    {
        std::ofstream out(path + ".tmp");
        if (!out) return false;
        out << "# u|v  (each friendship once, u < v)\n";
        for (int u = 0; u < app.graph.vertexCount(); u++) {
            const SinglyLinkedList<int>* nbrs = app.graph.neighbors(u);
            if (nbrs == nullptr) continue;
            nbrs->forEach([&](const int& v) {
                if (u < v) out << u << "|" << v << "\n";
            });
        }
        if (!out) return false;
    }
    return commitTmp(path);
}

// Complexity: O(U + R)
bool saveRequests(const AppState& app, const std::string& path) {
    {
        std::ofstream out(path + ".tmp");
        if (!out) return false;
        out << "# fromId|toId|timestamp\n";
        for (int i = 0; i < app.users.size(); i++) {
            User* u = app.users[i];
            if (u == nullptr) continue;
            u->incomingRequests.forEach([&](const FriendRequest& r) {
                out << r.fromUserId << "|" << r.toUserId << "|" << r.timestamp << "\n";
            });
        }
        if (!out) return false;
    }
    return commitTmp(path);
}

// ---- first run -------------------------------------------------------------

// Adds a demo post directly (not through Posts::createPost) so it doesn't land on
// anyone's undo stack or in the audit log.
static void addSeedPost(AppState& app, const std::string& username, const std::string& text, long long ts) {
    User* u = app.findUser(username);
    if (u == nullptr) return;
    int id = app.posts.size();
    app.posts.pushBack(new Post(id, u->getId(), text, ts));
    u->postIds.pushFront(id);
}

// Complexity: O(seed users * hash cost + seed edges)
bool seedDemoData(AppState& app) {
    std::ifstream usersIn(pathIn(app, "seed/users.csv"));
    if (!usersIn) return false;

    std::string line;
    DynamicArray<std::string> f;
    bool header = true;
    while (std::getline(usersIn, line)) {
        line = Utils::trim(line);
        if (header) { header = false; continue; }          // username,displayName,password,city,isAdmin
        if (isSkippable(line)) continue;
        Utils::split(line, ',', f);
        if (f.size() < 5) continue;
        int id = Auth::registerUser(app, Utils::trim(f[0]), Utils::trim(f[1]), Utils::trim(f[2]),
                                    Utils::trim(f[4]) == "1");
        if (id >= 0) app.users[id]->setCity(Utils::trim(f[3]));
    }

    std::ifstream edgesIn(pathIn(app, "seed/friendships.csv"));
    header = true;
    while (edgesIn && std::getline(edgesIn, line)) {
        line = Utils::trim(line);
        if (header) { header = false; continue; }
        if (isSkippable(line)) continue;
        Utils::split(line, ',', f);
        if (f.size() < 2) continue;
        User* a = app.findUser(Utils::trim(f[0]));
        User* b = app.findUser(Utils::trim(f[1]));
        if (a != nullptr && b != nullptr) app.graph.addEdge(a->getId(), b->getId());
    }

    // A few posts so the feed and trending screens aren't empty on first run.
    long long now = Utils::nowEpoch();
    addSeedPost(app, "ali",   "Just finished my DSA project!",            now - 7200);
    addSeedPost(app, "sara",  "Anyone up for chai at the Hostel 3 cafe?", now - 5400);
    addSeedPost(app, "ahmed", "BFS finally makes sense to me.",           now - 3600);
    addSeedPost(app, "zain",  "Welcome to GIKI Connect, everyone.",       now - 1800);
    addSeedPost(app, "hina",  "Graph theory is everywhere.",              now - 600);

    return saveAll(app);
}

} // namespace Storage
