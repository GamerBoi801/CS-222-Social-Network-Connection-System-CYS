#pragma once
// =====================================================================
//  Auth  -  registration, login, passwords
//  Owner : P3
//  Security: salted password hashing, lockout after 3 failed logins, banned check
// =====================================================================
#include <string>
#include "services/AppState.h"

namespace Auth {

bool        isValidUsername(const std::string& username);
bool        isStrongPassword(const std::string& password);
std::string generateSalt();
std::string hashPassword(const std::string& password, const std::string& salt);

int         registerUser(AppState& app, const std::string& username,
                         const std::string& displayName, const std::string& password,
                         bool isAdmin = false);                 // returns new id or -1
LoginResult login(AppState& app, const std::string& username, const std::string& password);
void        logout(AppState& app);
bool        changePassword(AppState& app, int userId, const std::string& oldPw, const std::string& newPw);

} // namespace Auth
