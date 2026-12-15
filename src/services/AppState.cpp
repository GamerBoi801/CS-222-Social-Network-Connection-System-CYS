// AppState  -  Owner: P2
#include "services/AppState.h"
#include "core/Utils.h"

// AppState OWNS every User and Post (they were created with new), so it deletes them.
// Deleted users are nullptr already; delete on nullptr is a no-op but we skip it for clarity.
// Complexity: O(U + P)
AppState::~AppState() {
    for (int i = 0; i < users.size(); i++) {
        if (users[i] != nullptr) delete users[i];
    }
    for (int i = 0; i < posts.size(); i++) {
        if (posts[i] != nullptr) delete posts[i];
    }
}

// Complexity: O(1)
User* AppState::getUser(int id) const {
    if (id < 0 || id >= users.size()) return nullptr;
    return users[id];
}

// Usernames are stored lowercase, so lookups are case-insensitive.
// Complexity: O(L) average (hash of the username)
User* AppState::findUser(const std::string& username) const {
    int id = -1;
    if (!usernameIndex.get(Utils::toLower(username), id)) return nullptr;
    return getUser(id);
}

// Complexity: O(1)
Post* AppState::getPost(int id) const {
    if (id < 0 || id >= posts.size()) return nullptr;
    Post* p = posts[id];
    if (p == nullptr || p->isDeleted()) return nullptr;
    return p;
}
