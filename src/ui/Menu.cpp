// Menus  -  Owner: P4
// Rule: menus only READ input and PRINT output. All logic lives in services/*, so it can be tested.
#include "ui/Menu.h"
#include "ui/Console.h"
#include "services/Auth.h"
#include "services/FriendService.h"
#include "services/PostService.h"
#include "services/NotificationService.h"
#include "services/UndoManager.h"
#include "services/Search.h"
#include "services/Admin.h"
#include "services/Storage.h"
#include "services/AuditLog.h"
#include "core/Utils.h"
#include <iostream>

namespace Menu {

// ---------------------------------------------------------------- helpers

static std::string nameOf(const AppState& app, int id) {
    User* u = app.getUser(id);
    return u ? "@" + u->getUsername() : std::string("(deleted)");
}

static void printUserLine(const AppState& app, int id, const std::string& extra = "") {
    User* u = app.getUser(id);
    if (u == nullptr) return;
    std::cout << "  [" << id << "] " << Console::BOLD << u->getDisplayName() << Console::RESET
              << "  @" << u->getUsername();
    if (!u->getCity().empty()) std::cout << "  (" << u->getCity() << ")";
    if (u->isAdmin())  std::cout << Console::YELLOW << " [ADMIN]" << Console::RESET;
    if (u->isBanned()) std::cout << Console::RED << " [BANNED]" << Console::RESET;
    if (!extra.empty()) std::cout << "  " << extra;
    std::cout << "\n";
}

static void printPostList(const AppState& app, const DynamicArray<int>& ids) {
    if (ids.empty()) { Console::printInfo("No posts to show."); return; }
    for (int i = 0; i < ids.size(); i++) {
        Post* p = app.getPost(ids[i]);
        if (p == nullptr) continue;
        User* a = app.getUser(p->getAuthorId());
        p->print(a ? a->getDisplayName() + " (@" + a->getUsername() + ")" : "(deleted)");
        if (app.currentUserId >= 0 && p->hasLiked(app.currentUserId))
            std::cout << "  " << Console::GREEN << "(you liked this)" << Console::RESET << "\n";
    }
}

// Asks for a username and resolves it; -1 (with a message) if unknown.
static int askUser(const AppState& app, const std::string& prompt) {
    std::string name = Console::readLine(prompt);
    if (name.empty()) return -1;
    if (name[0] == '@') name = name.substr(1);
    int id = Search::byUsername(app, name);
    if (id < 0) Console::printError("No user called '" + name + "'.");
    return id;
}

static void printPath(const AppState& app, const DynamicArray<int>& path) {
    std::cout << "  ";
    for (int i = 0; i < path.size(); i++) {
        if (i > 0) std::cout << Console::CYAN << " -> " << Console::RESET;
        std::cout << nameOf(app, path[i]);
    }
    std::cout << "\n";
}

static const char* actionName(ActionType t) {
    switch (t) {
        case ActionType::SendRequest:   return "send friend request to";
        case ActionType::AcceptRequest: return "accept friend request from";
        case ActionType::Unfriend:      return "unfriend";
        case ActionType::CreatePost:    return "create post";
        case ActionType::LikePost:      return "like post";
    }
    return "?";
}

// ---------------------------------------------------------------- main menu

static void doLogin(AppState& app) {
    std::string user = Console::readLine("Username: ");
    std::string pw   = Console::readPassword("Password: ");
    switch (Auth::login(app, user, pw)) {
        case LoginResult::Success: {
            User* u = app.currentUser();
            Console::printSuccess("Welcome back, " + u->getDisplayName() + "!");
            if (u->isAdmin()) runAdminMenu(app); else runUserMenu(app);
            break;
        }
        case LoginResult::NoSuchUser:    Console::printError("No such user."); break;
        case LoginResult::WrongPassword: Console::printError("Wrong password."); break;
        case LoginResult::LockedOut:     Console::printError("Account locked after 3 failed attempts. Ask an admin to unlock it."); break;
        case LoginResult::Banned:        Console::printError("This account has been banned."); break;
    }
}

static void doRegister(AppState& app) {
    Console::printInfo("Username: 3-20 chars, a-z 0-9 _ . , starting with a letter.");
    std::string user = Utils::toLower(Console::readLine("Username: "));
    if (!Auth::isValidUsername(user)) { Console::printError("Invalid username."); return; }
    if (app.findUser(user) != nullptr) { Console::printError("That username is taken."); return; }
    std::string display = Console::readLine("Display name: ");
    Console::printInfo("Password: at least 6 chars with a letter and a digit.");
    std::string pw  = Console::readPassword("Password: ");
    std::string pw2 = Console::readPassword("Repeat password: ");
    if (pw != pw2) { Console::printError("Passwords don't match."); return; }
    if (!Auth::isStrongPassword(pw)) { Console::printError("Password too weak."); return; }
    int id = Auth::registerUser(app, user, display, pw);
    if (id < 0) { Console::printError("Registration failed."); return; }
    std::string city = Console::readLine("City (optional): ");
    if (!city.empty()) app.getUser(id)->setCity(city);
    Storage::saveAll(app);
    Console::printSuccess("Account created! You can log in now.");
}

void runMainMenu(AppState& app) {
    while (true) {
        Console::printHeader("Welcome");
        // Skip featured entries that were deleted since (the ring may still hold an old id)
        for (int tries = 0; tries < app.featuredUsers.size(); tries++) {
            int fid = app.featuredUsers.next();
            User* f = app.getUser(fid);
            if (f != nullptr && !f->isBanned()) {
                std::cout << "  ⭐ Featured: " << f->getDisplayName() << " (@" << f->getUsername() << ")\n\n";
                break;
            }
        }
        std::cout << "  1. Login\n  2. Register\n  0. Save & Exit\n";
        int c = Console::readInt("> ", 0, 2);
        if (c == 0) return;
        if (c == 1) doLogin(app);
        if (c == 2) doRegister(app);
    }
}

// ---------------------------------------------------------------- user menu

void runUserMenu(AppState& app) {
    while (app.currentUser() != nullptr) {
        User* me = app.currentUser();
        Console::printHeader("Home");
        std::cout << "  Hi " << me->getDisplayName() << "  |  🔔 " << Notify::unreadCount(app, me->getId())
                  << "  |  📨 " << me->incomingRequests.size() << "\n\n";
        std::cout << "  1. Feed\n  2. My posts\n  3. Friends\n  4. Search users\n  5. Notifications\n"
                     "  6. Profile settings\n  7. Undo last action\n  8. Trending posts\n  0. Logout\n";
        int c = Console::readInt("> ", 0, 8);
        switch (c) {
            case 0: Auth::logout(app); Storage::saveAll(app); return;
            case 1: feedScreen(app); break;
            case 2: postsMenu(app); break;
            case 3: friendsMenu(app); break;
            case 4: searchMenu(app); break;
            case 5: notificationsScreen(app); break;
            case 6: profileSettings(app); break;
            case 7: {
                Action a;
                if (!Undo::peekLast(app, me->getId(), a)) { Console::printInfo("Nothing to undo."); break; }
                std::string desc = std::string(actionName(a.type)) + " " +
                    ((a.type == ActionType::CreatePost || a.type == ActionType::LikePost)
                        ? "#" + std::to_string(a.targetId) : nameOf(app, a.targetId));
                if (!Console::confirm("Undo: " + desc + "?")) break;
                if (Undo::undoLast(app, me->getId())) Console::printSuccess("Undone: " + desc);
                else Console::printError("Couldn't undo (it may no longer apply).");
                break;
            }
            case 8: {
                DynamicArray<int> top;
                Posts::trending(app, 5, top);
                Console::printHeader("Trending");
                printPostList(app, top);
                Console::pause();
                break;
            }
        }
    }
}

// ---------------------------------------------------------------- admin menu

static void listAllUsers(AppState& app) {
    DynamicArray<int> ids;
    Admin::listUsersSorted(app, ids);
    Console::printHeader("All users (A-Z, AVL in-order)");
    for (int i = 0; i < ids.size(); i++)
        printUserLine(app, ids[i], std::to_string(app.graph.degree(ids[i])) + " friends");
    std::cout << "  Total: " << ids.size() << "   (AVL height " << app.sortedUsers.treeHeight() << ")\n";
}

void runAdminMenu(AppState& app) {
    while (app.currentUser() != nullptr) {
        Console::printHeader("Admin panel");
        std::cout << "  1. All users (sorted)\n  2. View profile\n  3. Ban / unban / unlock\n  4. Delete user\n"
                     "  5. Network stats\n  6. Suspicious accounts\n  7. Trending posts\n"
                     "  8. Sorting benchmark\n  9. Export network (.dot)\n 10. Audit log (last 20)\n"
                     " 11. Delete a post\n  0. Logout\n";
        int c = Console::readInt("> ", 0, 11);
        switch (c) {
            case 0: Auth::logout(app); Storage::saveAll(app); return;
            case 1: listAllUsers(app); Console::pause(); break;
            case 2: { int id = askUser(app, "Username: "); if (id >= 0) viewProfile(app, id); break; }
            case 3: {
                int id = askUser(app, "Username: ");
                if (id < 0) break;
                User* u = app.getUser(id);
                if (u->isBanned() || u->isLockedOut()) {
                    std::string what = u->isBanned() ? "Unbanned" : "Unlocked";
                    if (Admin::unbanUser(app, id)) Console::printSuccess(what + " @" + u->getUsername());
                } else if (u->isAdmin()) {
                    Console::printError("Admins can't be banned.");
                } else if (Console::confirm("Ban @" + u->getUsername() + "?")) {
                    if (Admin::banUser(app, id)) Console::printSuccess("Banned @" + u->getUsername());
                }
                Storage::saveAll(app);
                break;
            }
            case 4: {
                int id = askUser(app, "Username: ");
                if (id < 0) break;
                std::string n = nameOf(app, id);
                if (!Console::confirm("PERMANENTLY delete " + n + " and all their data?")) break;
                if (Admin::deleteUser(app, id)) { Console::printSuccess("Deleted " + n); Storage::saveAll(app); }
                else Console::printError("Couldn't delete (you can't delete yourself).");
                break;
            }
            case 5: {
                Console::printHeader("Network stats");
                Admin::printStats(Admin::computeStats(app), app);
                Console::pause();
                break;
            }
            case 6: {
                DynamicArray<int> sus;
                Admin::suspiciousAccounts(app, sus);
                Console::printHeader("Suspicious accounts");
                Console::printInfo("Rule: >= 10 requests sent and < 20% accepted.");
                if (sus.empty()) Console::printSuccess("None found.");
                for (int i = 0; i < sus.size(); i++) {
                    User* u = app.getUser(sus[i]);
                    printUserLine(app, sus[i], std::to_string(u->getRequestsAccepted()) + "/" +
                                  std::to_string(u->getRequestsSent()) + " accepted");
                }
                Console::pause();
                break;
            }
            case 7: {
                DynamicArray<int> top;
                Posts::trending(app, 10, top);
                Console::printHeader("Trending");
                printPostList(app, top);
                Console::pause();
                break;
            }
            case 8: {
                int n = Console::readInt("Array size (100 - 50000): ", 100, 50000);
                Console::printInfo("Running... (bubble/insertion are slow for big n)");
                Admin::runSortingBenchmark(n);
                Console::pause();
                break;
            }
            case 9: {
                std::string path = Console::readLine("File name [network.dot]: ");
                if (path.empty()) path = "network.dot";
                if (Admin::exportNetwork(app, path)) {
                    Console::printSuccess("Written " + path);
                    Console::printInfo("Render it with:  dot -Tpng " + path + " -o network.png");
                } else Console::printError("Couldn't write " + path);
                break;
            }
            case 10: Console::printHeader("Audit log"); AuditLog::printTail(20); Console::pause(); break;
            case 11: {
                int pid = Console::readInt("Post id: ", 0, 1000000000);
                if (Posts::deletePost(app, app.currentUserId, pid)) Console::printSuccess("Post deleted.");
                else Console::printError("No such post.");
                break;
            }
        }
    }
}

// ---------------------------------------------------------------- friends

void friendsMenu(AppState& app) {
    while (true) {
        User* me = app.currentUser();
        if (me == nullptr) return;
        int my = me->getId();
        Console::printHeader("Friends");
        std::cout << "  1. My friends\n  2. Pending requests (" << me->incomingRequests.size() << ")\n"
                     "  3. Send request\n  4. Unfriend\n  5. People you may know\n"
                     "  6. Mutual friends with...\n  7. How am I connected to...?\n  0. Back\n";
        int c = Console::readInt("> ", 0, 7);
        if (c == 0) return;
        switch (c) {
            case 1: {
                DynamicArray<int> f;
                Friends::listFriends(app, my, f);
                Console::printHeader("My friends (" + std::to_string(f.size()) + ")");
                if (f.empty()) Console::printInfo("No friends yet. Try 'People you may know'.");
                for (int i = 0; i < f.size(); i++) printUserLine(app, f[i]);
                Console::pause();
                break;
            }
            case 2: {
                while (!me->incomingRequests.empty()) {
                    Console::printHeader("Pending requests (oldest first)");
                    int n = 1;
                    me->incomingRequests.forEach([&](const FriendRequest& r) {
                        std::cout << "  " << n++ << ". " << nameOf(app, r.fromUserId)
                                  << "  (" << Utils::formatTime(r.timestamp) << ")\n";
                    });
                    FriendRequest next = me->incomingRequests.peek();
                    std::cout << "\n  Next: " << nameOf(app, next.fromUserId) << "\n"
                              << "  1. Accept   2. Reject   0. Back\n";
                    int a = Console::readInt("> ", 0, 2);
                    if (a == 0) break;
                    Friends::respondToNextRequest(app, my, a == 1);
                    if (a == 1) Console::printSuccess("You are now friends with " + nameOf(app, next.fromUserId));
                    else Console::printInfo("Request rejected.");
                }
                if (me->incomingRequests.empty()) Console::printInfo("No pending requests.");
                break;
            }
            case 3: {
                int id = askUser(app, "Send request to username: ");
                if (id < 0) break;
                if (id == my) Console::printError("That's you!");
                else if (app.graph.areFriends(my, id)) Console::printInfo("You are already friends.");
                else if (Friends::hasPendingRequest(app, id, my)) Console::printInfo("They already sent you a request: check Pending requests.");
                else if (Friends::sendRequest(app, my, id)) Console::printSuccess("Request sent to " + nameOf(app, id));
                else Console::printError("Couldn't send (already pending, or the user is banned).");
                break;
            }
            case 4: {
                int id = askUser(app, "Unfriend username: ");
                if (id < 0) break;
                if (!app.graph.areFriends(my, id)) { Console::printError("You're not friends."); break; }
                if (Console::confirm("Unfriend " + nameOf(app, id) + "?") && Friends::unfriend(app, my, id))
                    Console::printSuccess("Unfriended. (You can undo this from the home menu.)");
                break;
            }
            case 5: {
                DynamicArray<int> sug, cnt;
                Friends::suggestions(app, my, 5, sug, cnt);
                Console::printHeader("People you may know");
                if (sug.empty()) Console::printInfo("No suggestions yet: add a friend first.");
                for (int i = 0; i < sug.size(); i++)
                    printUserLine(app, sug[i], std::to_string(cnt[i]) + " mutual friend" + (cnt[i] == 1 ? "" : "s"));
                if (!sug.empty() && Console::confirm("Send a request to one of them?")) {
                    int pick = Console::readInt("Number in [ ] (user id): ", 0, app.users.size() - 1);
                    if (sug.indexOf(pick) < 0) Console::printError("Not in the list.");
                    else if (Friends::sendRequest(app, my, pick)) Console::printSuccess("Request sent to " + nameOf(app, pick));
                    else Console::printError("Couldn't send (maybe already pending).");
                }
                break;
            }
            case 6: {
                int id = askUser(app, "Mutual friends with username: ");
                if (id < 0) break;
                DynamicArray<int> m;
                Friends::mutualFriends(app, my, id, m);
                Console::printHeader("Mutual friends with " + nameOf(app, id));
                if (m.empty()) Console::printInfo("None.");
                for (int i = 0; i < m.size(); i++) printUserLine(app, m[i]);
                Console::pause();
                break;
            }
            case 7: {
                int id = askUser(app, "Connect to username: ");
                if (id < 0) break;
                DynamicArray<int> path;
                if (!Friends::connectionPath(app, my, id, path)) {
                    Console::printInfo("You're not connected to " + nameOf(app, id) + " at all.");
                } else {
                    Console::printHeader("Shortest connection (BFS)");
                    printPath(app, path);
                    std::cout << "  " << path.size() - 1 << " degree" << (path.size() == 2 ? "" : "s")
                              << " of separation\n";
                }
                Console::pause();
                break;
            }
        }
    }
}

// ---------------------------------------------------------------- posts

void postsMenu(AppState& app) {
    while (true) {
        User* me = app.currentUser();
        if (me == nullptr) return;
        Console::printHeader("My posts");
        std::cout << "  1. New post\n  2. My posts\n  3. Edit post\n  4. Delete post\n  0. Back\n";
        int c = Console::readInt("> ", 0, 4);
        if (c == 0) return;
        switch (c) {
            case 1: {
                std::string text = Console::readLine("What's on your mind? (max 280 chars)\n> ");
                int id = Posts::createPost(app, me->getId(), text);
                if (id >= 0) Console::printSuccess("Posted (#" + std::to_string(id) + ").");
                else Console::printError("Post must be 1-280 characters.");
                break;
            }
            case 2: {
                DynamicArray<int> ids;
                Posts::userPosts(app, me->getId(), ids);
                Console::printHeader("My posts (" + std::to_string(ids.size()) + ")");
                printPostList(app, ids);
                Console::pause();
                break;
            }
            case 3: {
                int pid = Console::readInt("Post id: ", 0, 1000000000);
                std::string text = Console::readLine("New text: ");
                if (Posts::editPost(app, me->getId(), pid, text)) Console::printSuccess("Post updated.");
                else Console::printError("Couldn't edit (not your post, or invalid text).");
                break;
            }
            case 4: {
                int pid = Console::readInt("Post id: ", 0, 1000000000);
                if (Console::confirm("Delete post #" + std::to_string(pid) + "?") &&
                    Posts::deletePost(app, me->getId(), pid))
                    Console::printSuccess("Post deleted.");
                else Console::printError("Not deleted.");
                break;
            }
        }
    }
}

// ---------------------------------------------------------------- feed

void feedScreen(AppState& app) {
    const int PAGE = 5;
    int page = 0;
    while (true) {
        User* me = app.currentUser();
        if (me == nullptr) return;
        DynamicArray<int> all;
        Posts::buildFeed(app, me->getId(), PAGE * (page + 1), all);   // only as much as needed
        Console::printHeader("Feed  (page " + std::to_string(page + 1) + ")");
        DynamicArray<int> shown;
        for (int i = page * PAGE; i < all.size(); i++) shown.pushBack(all[i]);
        printPostList(app, shown);
        bool hasMore = all.size() == PAGE * (page + 1);
        std::cout << "\n  1. Like   2. Unlike   3. Next page   4. Previous page   0. Back\n";
        int c = Console::readInt("> ", 0, 4);
        if (c == 0) return;
        if (c == 1 || c == 2) {
            int pid = Console::readInt("Post id: ", 0, 1000000000);
            bool ok = (c == 1) ? Posts::likePost(app, me->getId(), pid) : Posts::unlikePost(app, me->getId(), pid);
            if (ok) Console::printSuccess(c == 1 ? "Liked ♥" : "Unliked.");
            else Console::printError(c == 1 ? "Can't like that (already liked, or not a friend's post)." : "You hadn't liked that.");
        }
        if (c == 3) { if (hasMore) page++; else Console::printInfo("That's the last page."); }
        if (c == 4 && page > 0) page--;
    }
}

// ---------------------------------------------------------------- search

void searchMenu(AppState& app) {
    while (true) {
        Console::printHeader("Search");
        std::cout << "  1. By username (autocomplete)\n  2. By city\n  0. Back\n";
        int c = Console::readInt("> ", 0, 2);
        if (c == 0) return;
        DynamicArray<int> ids;
        if (c == 1) {
            std::string prefix = Console::readLine("Username starts with: ");
            DynamicArray<std::string> names;
            Search::autocomplete(app, prefix, 10, names);
            for (int i = 0; i < names.size(); i++) {
                int id = Search::byUsername(app, names[i]);
                if (id >= 0) ids.pushBack(id);
            }
        } else {
            Search::byCity(app, Console::readLine("City: "), ids);
        }
        if (ids.empty()) { Console::printInfo("No matches."); continue; }
        for (int i = 0; i < ids.size(); i++) {
            std::cout << "  " << i + 1 << ".";
            printUserLine(app, ids[i]);
        }
        int pick = Console::readInt("Open profile # (0 = back): ", 0, ids.size());
        if (pick > 0) viewProfile(app, ids[pick - 1]);
    }
}

// ---------------------------------------------------------------- profile

void viewProfile(AppState& app, int userId) {
    User* me = app.currentUser();
    if (me == nullptr) return;
    int current = userId;
    while (true) {
        User* u = app.getUser(current);
        if (u == nullptr) { Console::printError("That user no longer exists."); return; }
        int my = me->getId();

        Console::printHeader("Profile");
        u->printProfile();
        std::cout << "  Friends: " << app.graph.degree(current) << "   Posts: " << u->postIds.size() << "\n";
        if (current != my) {
            if (app.graph.areFriends(my, current)) std::cout << Console::GREEN << "  ✔ You are friends\n" << Console::RESET;
            else if (Friends::hasPendingRequest(app, my, current)) std::cout << "  Request pending\n";
            DynamicArray<int> m;
            Friends::mutualFriends(app, my, current, m);
            std::cout << "  Mutual friends: " << m.size();
            for (int i = 0; i < m.size() && i < 5; i++) std::cout << (i ? ", " : "  (") << nameOf(app, m[i]);
            if (!m.empty()) std::cout << (m.size() > 5 ? ", ...)" : ")");
            std::cout << "\n";
        }
        std::cout << "\n  Recent posts:\n";
        DynamicArray<int> posts, recent;
        Posts::userPosts(app, current, posts);
        for (int i = 0; i < posts.size() && i < 3; i++) recent.pushBack(posts[i]);
        printPostList(app, recent);

        std::cout << "\n  1. Add friend   2. View their friends   3. Open a friend's profile   "
                  << "4. Back (" << me->profileHistory.size() << ")   0. Close\n";
        int c = Console::readInt("> ", 0, 4);
        if (c == 0) { me->profileHistory.clear(); return; }
        if (c == 1) {
            if (current == my) Console::printError("That's you!");
            else if (Friends::sendRequest(app, my, current)) Console::printSuccess("Request sent.");
            else Console::printError("Couldn't send (already friends or pending).");
        }
        if (c == 2 || c == 3) {
            DynamicArray<int> f;
            Friends::listFriends(app, current, f);
            for (int i = 0; i < f.size(); i++) { std::cout << "  " << i + 1 << "."; printUserLine(app, f[i]); }
            if (f.empty()) Console::printInfo("No friends.");
            if (c == 3 && !f.empty()) {
                int pick = Console::readInt("Open # (0 = cancel): ", 0, f.size());
                if (pick > 0) {
                    me->profileHistory.push(current);   // remember where we came from
                    current = f[pick - 1];
                }
            } else Console::pause();
        }
        if (c == 4) {
            if (me->profileHistory.empty()) { return; }
            current = me->profileHistory.pop();         // stack = browser "Back" button
        }
    }
}

void profileSettings(AppState& app) {
    while (true) {
        User* me = app.currentUser();
        if (me == nullptr) return;
        Console::printHeader("Profile settings");
        me->printProfile();
        std::cout << "\n  1. Display name\n  2. Bio\n  3. City\n  4. Change password\n  0. Back\n";
        int c = Console::readInt("> ", 0, 4);
        if (c == 0) { Storage::saveAll(app); return; }
        if (c == 1) {
            std::string v = Console::readLine("New display name: ");
            if (v.empty() || v.size() > 40) Console::printError("1-40 characters please.");
            else { me->setDisplayName(v); Console::printSuccess("Saved."); }
        }
        if (c == 2) {
            std::string v = Console::readLine("New bio (max 160): ");
            if (v.size() > 160) Console::printError("Too long.");
            else { me->setBio(v); Console::printSuccess("Saved."); }
        }
        if (c == 3) { me->setCity(Console::readLine("New city: ")); Console::printSuccess("Saved."); }
        if (c == 4) {
            std::string oldPw = Console::readPassword("Current password: ");
            std::string newPw = Console::readPassword("New password: ");
            std::string again = Console::readPassword("Repeat new password: ");
            if (newPw != again) Console::printError("Passwords don't match.");
            else if (Auth::changePassword(app, me->getId(), oldPw, newPw)) Console::printSuccess("Password changed.");
            else Console::printError("Wrong current password, or the new one is too weak.");
        }
        AuditLog::log(me->getId(), "EDIT_PROFILE", "option=" + std::to_string(c));
    }
}

void notificationsScreen(AppState& app) {
    if (app.currentUser() == nullptr) return;
    Console::printHeader("Notifications");
    Notify::showAndClear(app, app.currentUserId);
    Console::pause();
}

} // namespace Menu
