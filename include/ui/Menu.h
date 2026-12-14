#pragma once
// =====================================================================
//  Menus  -  every screen of the console app
//  Owner : P4
// =====================================================================
#include "services/AppState.h"

namespace Menu {

void runMainMenu(AppState& app);      // login / register / exit
void runUserMenu(AppState& app);      // after a normal user logs in
void runAdminMenu(AppState& app);     // after an admin logs in

void friendsMenu(AppState& app);
void postsMenu(AppState& app);
void feedScreen(AppState& app);
void searchMenu(AppState& app);
void viewProfile(AppState& app, int userId);
void profileSettings(AppState& app);
void notificationsScreen(AppState& app);

} // namespace Menu
