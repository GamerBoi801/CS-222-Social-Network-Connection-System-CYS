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
#include <iostream>

namespace Menu {

// TODO(P4): Loop:
//   Header "GIKI CONNECT" + "Featured: @<featuredUsers.next()>"
//   1. Login   2. Register   0. Save & Exit
//   Login -> Auth::login; print a clear message for each LoginResult;
//            on Success -> runAdminMenu or runUserMenu depending on isAdmin().
//   Register -> ask username, display name, password (twice) -> Auth::registerUser.
//   Exit -> return (main saves).
void runMainMenu(AppState& app) {
    Console::printInfo("Main menu not implemented yet (TODO P4).");
}

// TODO(P4): Loop until logout:
//   Header with "Hi <name>  |  🔔 <unread>  |  📨 <pending requests>"
//   1. Feed   2. My posts   3. Friends   4. Search users   5. Notifications
//   6. Profile settings   7. Undo last action   0. Logout
void runUserMenu(AppState& app) {
}

// TODO(P4): Loop until logout:
//   1. All users (sorted)   2. View profile   3. Ban / unban   4. Delete user
//   5. Network stats   6. Suspicious accounts   7. Trending posts
//   8. Sorting benchmark   9. Export network (.dot)   10. Audit log (last 20)   0. Logout
void runAdminMenu(AppState& app) {
}

// TODO(P4): 1. My friends (sorted)   2. Pending requests (list + accept/reject next)
//           3. Send request (by username)   4. Unfriend   5. People you may know (top 5 + mutual count)
//           6. Mutual friends with...   7. How am I connected to...? (print "A -> B -> C", N degrees)
void friendsMenu(AppState& app) {
}

// TODO(P4): 1. New post   2. My posts   3. Edit post   4. Delete post
void postsMenu(AppState& app) {
}

// TODO(P4): Show Posts::buildFeed(limit 10) as pages; options: like/unlike by post id, next page, back.
void feedScreen(AppState& app) {
}

// TODO(P4): Type a prefix -> show Search::autocomplete results -> pick one -> viewProfile.
//           Also: search by city.
void searchMenu(AppState& app) {
}

// TODO(P4): Push userId onto currentUser->profileHistory. Show the profile card, friend count,
//           mutual friends with you, their posts. Options: add friend, view their friend list,
//           Back (pop profileHistory -> show the previous profile).
void viewProfile(AppState& app, int userId) {
}

// TODO(P4): Edit display name / bio / city, change password.
void profileSettings(AppState& app) {
}

// TODO(P4): Notify::showAndClear, then pause.
void notificationsScreen(AppState& app) {
}

} // namespace Menu
