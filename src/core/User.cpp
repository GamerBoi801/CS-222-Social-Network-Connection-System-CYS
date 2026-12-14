// User  -  Owner: P3
#include "core/User.h"
#include "core/Utils.h"
#include <iostream>

User::User()
    : id(-1), admin(false), banned(false), failedLogins(0), createdAt(0),
      requestsSent(0), requestsAccepted(0) {}

User::User(int id, const std::string& username, const std::string& displayName)
    : id(id), username(username), displayName(displayName), admin(false), banned(false),
      failedLogins(0), createdAt(0), requestsSent(0), requestsAccepted(0) {}

// TODO(P3): failedLogins++.
void User::recordFailedLogin() {
}

// TODO(P3): failedLogins = 0.
void User::resetFailedLogins() {
}

// TODO(P3): return failedLogins >= MAX_FAILED_LOGINS.
bool User::isLockedOut() const {
    return false;
}

// TODO(P3): requestsSent++.
void User::incrementRequestsSent() {
}

// TODO(P3): requestsAccepted++.
void User::incrementRequestsAccepted() {
}

// TODO(P3): Set the three counters directly (Storage uses this when loading).
void User::setCounters(int failed, int sent, int accepted) {
}

// TODO(P3): notifications.enqueue(n).
void User::addNotification(const Notification& n) {
}

// TODO(P3): Print a nice profile card: display name, @username, city, bio, joined date,
//           [ADMIN]/[BANNED] tags. (Friend count and posts are printed by the Menu,
//           since User doesn't know about the graph.)
void User::printProfile() const {
}

// TODO(P3): Build one line in the users.txt format (see services/Storage.h).
//           Run free-text fields (displayName, bio, city) through Utils::escapeField.
std::string User::serialize() const {
    return "";
}

// TODO(P3): Utils::split(line, '|', fields). If fields.size() != 13 return nullptr.
//           Create the User with new, fill every field (std::stoi / std::stoll), return it.
//           Wrap the conversions in try/catch so a corrupt line returns nullptr instead of crashing.
User* User::deserialize(const std::string& line) {
    return nullptr;
}
