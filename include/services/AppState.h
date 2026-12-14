#pragma once
// =====================================================================
//  AppState  -  ALL in-memory data of the running app, in one place.
//  AGREED BY THE WHOLE TEAM ON DAY 1. Every service function takes AppState&.
//  Owner : P2 (destructor + helpers), contents agreed by all
//
//  INVARIANTS (everyone must keep these true):
//   * users[i]->getId() == i == graph vertex i   (users[i] == nullptr if deleted)
//   * posts[i]->getId() == i
//   * a username is in usernameIndex, sortedUsers and usernameTrie  <=>  that user exists
// =====================================================================
#include <string>
#include "ds/DynamicArray.h"
#include "ds/HashMap.h"
#include "ds/AVLTree.h"
#include "ds/Trie.h"
#include "ds/CircularLinkedList.h"
#include "graph/Graph.h"
#include "core/User.h"
#include "core/Post.h"

struct AppState {
    DynamicArray<User*>       users;          // index = user id (owns the User objects)
    DynamicArray<Post*>       posts;          // index = post id (owns the Post objects)
    HashMap<std::string, int> usernameIndex;  // username -> id, O(1) lookups
    AVLTree<std::string, int> sortedUsers;    // username -> id, sorted listing
    Trie                      usernameTrie;   // prefix search
    Graph                     graph;          // friendships
    CircularLinkedList<int>   featuredUsers;  // home-screen carousel
    int                       currentUserId = -1;   // -1 = nobody logged in
    std::string               dataDir = "data";

    AppState() = default;
    ~AppState();
    AppState(const AppState&) = delete;
    AppState& operator=(const AppState&) = delete;

    User* getUser(int id) const;                     // nullptr if invalid/deleted
    User* findUser(const std::string& username) const;
    Post* getPost(int id) const;                     // nullptr if invalid/deleted
    User* currentUser() const { return getUser(currentUserId); }
};
