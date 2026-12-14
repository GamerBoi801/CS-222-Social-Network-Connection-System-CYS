// AppState  -  Owner: P2
#include "services/AppState.h"
#include "core/Utils.h"

// TODO(P2): delete every non-null User* in users and every non-null Post* in posts.
AppState::~AppState() {
}

// TODO(P2): Return users[id] if 0 <= id < users.size(), else nullptr.
User* AppState::getUser(int id) const {
    return nullptr;
}

// TODO(P2): usernameIndex.get(Utils::toLower(username), id) -> getUser(id); nullptr if not found.
User* AppState::findUser(const std::string& username) const {
    return nullptr;
}

// TODO(P2): Return posts[id] if in range and not deleted, else nullptr.
Post* AppState::getPost(int id) const {
    return nullptr;
}
