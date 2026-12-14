// Auth  -  Owner: P3
#include "services/Auth.h"
#include "services/AuditLog.h"
#include "core/Utils.h"
#include "ds/HashMap.h"
#include <random>

namespace Auth {

// TODO(P3): 3-20 chars, only a-z, 0-9, '_' and '.', must start with a letter.
bool isValidUsername(const std::string& username) {
    return false;
}

// TODO(P3): At least 6 chars with at least one letter and one digit.
bool isStrongPassword(const std::string& password) {
    return false;
}

// TODO(P3): 16 random hex chars (std::random_device + std::mt19937).
std::string generateSalt() {
    return "";
}

// TODO(P3): Key stretching: h = hashKey(salt + password); repeat 1000 times: h = hashKey(salt + to_string(h)).
//           Return h as a hex string. Explain in the viva WHY a salt stops identical passwords
//           from producing identical hashes (and rainbow tables), and why repeating slows brute force.
//           (In real systems use bcrypt/Argon2, not our own hash. Say that in the report.)
std::string hashPassword(const std::string& password, const std::string& salt) {
    return "";
}

// TODO(P3): 1. Lowercase the username; validate it and the password strength; reject duplicates (usernameIndex).
//           2. id = app.graph.addVertex()  (must equal app.users.size()!)
//           3. new User, setPassword(hashPassword(pw, salt), salt), setCreatedAt(Utils::nowEpoch()), setAdmin.
//           4. users.pushBack, usernameIndex.put, sortedUsers.insert, usernameTrie.insert, featuredUsers.insert.
//           5. AuditLog::log(id, "REGISTER", username). Return id (or -1 on failure).
int registerUser(AppState& app, const std::string& username, const std::string& displayName,
                 const std::string& password, bool isAdmin) {
    return -1;
}

// TODO(P3): Find the user -> NoSuchUser. Banned -> Banned. isLockedOut() -> LockedOut.
//           Wrong hash -> recordFailedLogin(), return WrongPassword.
//           Success -> resetFailedLogins(), app.currentUserId = id. Log every outcome.
LoginResult login(AppState& app, const std::string& username, const std::string& password) {
    return LoginResult::NoSuchUser;
}

// TODO(P3): Log it, then currentUserId = -1.
void logout(AppState& app) {
}

// TODO(P3): Verify the old password, check the new one's strength, then set a new salt + hash.
bool changePassword(AppState& app, int userId, const std::string& oldPw, const std::string& newPw) {
    return false;
}

} // namespace Auth
