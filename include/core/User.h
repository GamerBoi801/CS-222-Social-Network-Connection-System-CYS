#pragma once
// =====================================================================
//  User  -  one account in the network. user id == graph vertex id == index in AppState::users
//  Owner : P3
//  Covers: Classes, plus composition of many of our data structures
// =====================================================================
#include <string>
#include "core/Types.h"
#include "ds/DoublyLinkedList.h"
#include "ds/LinkedQueue.h"
#include "ds/ArrayQueue.h"
#include "ds/LinkedStack.h"
#include "ds/ArrayStack.h"

class User {
private:
    int         id;
    std::string username;      // unique, lowercase, used to log in
    std::string displayName;
    std::string bio;
    std::string city;
    std::string passwordHash;
    std::string salt;
    bool        admin;
    bool        banned;
    int         failedLogins;
    long long   createdAt;
    int         requestsSent;      // for the suspicious-account detector
    int         requestsAccepted;  // (how many of MY sent requests were accepted)

public:
    // ---- per-user data structures (public on purpose so services can use them) ----
    DoublyLinkedList<int>       postIds;           // own posts, newest at FRONT
    LinkedQueue<FriendRequest>  incomingRequests;  // pending requests, FIFO
    ArrayQueue<Notification>    notifications;     // inbox
    LinkedStack<Action>         undoStack;         // last action on top
    ArrayStack<int>             profileHistory;    // profiles visited, for "Back"

    static const int MAX_FAILED_LOGINS = 3;

    User();
    User(int id, const std::string& username, const std::string& displayName);

    // ---- getters ----
    int                getId() const          { return id; }
    const std::string& getUsername() const    { return username; }
    const std::string& getDisplayName() const { return displayName; }
    const std::string& getBio() const         { return bio; }
    const std::string& getCity() const        { return city; }
    const std::string& getPasswordHash() const{ return passwordHash; }
    const std::string& getSalt() const        { return salt; }
    bool               isAdmin() const        { return admin; }
    bool               isBanned() const       { return banned; }
    int                getFailedLogins() const{ return failedLogins; }
    long long          getCreatedAt() const   { return createdAt; }
    int                getRequestsSent() const{ return requestsSent; }
    int                getRequestsAccepted() const { return requestsAccepted; }

    // ---- setters ----
    void setDisplayName(const std::string& v) { displayName = v; }
    void setBio(const std::string& v)         { bio = v; }
    void setCity(const std::string& v)        { city = v; }
    void setPassword(const std::string& hash, const std::string& newSalt) { passwordHash = hash; salt = newSalt; }
    void setAdmin(bool v)                     { admin = v; }
    void setBanned(bool v)                    { banned = v; }
    void setCreatedAt(long long t)            { createdAt = t; }

    // ---- behaviour (implemented in src/core/User.cpp) ----
    void recordFailedLogin();
    void resetFailedLogins();
    bool isLockedOut() const;
    void incrementRequestsSent();
    void incrementRequestsAccepted();
    void setCounters(int failed, int sent, int accepted);   // used by Storage when loading
    void addNotification(const Notification& n);
    void printProfile() const;

    // ---- persistence (one line in data/users.txt) ----
    std::string  serialize() const;
    static User* deserialize(const std::string& line);   // returns nullptr on a bad line
};
