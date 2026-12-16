// Notify  -  Owner: P4
#include "services/NotificationService.h"
#include "core/Utils.h"
#include <iostream>

namespace Notify {

// Complexity: O(1) amortised
void push(AppState& app, int toUserId, NotificationType type, int fromUserId, int refId, const std::string& text) {
    User* u = app.getUser(toUserId);
    if (u == nullptr) return;
    Notification n;
    n.type       = type;
    n.fromUserId = fromUserId;
    n.refId      = refId;
    n.timestamp  = Utils::nowEpoch();
    n.text       = text;
    u->addNotification(n);
}

// Complexity: O(1)
int unreadCount(const AppState& app, int userId) {
    User* u = app.getUser(userId);
    return u ? u->notifications.size() : 0;
}

static const char* iconFor(NotificationType t) {
    switch (t) {
        case NotificationType::FriendRequest:   return "📨";
        case NotificationType::RequestAccepted: return "🤝";
        case NotificationType::PostLiked:       return "♥ ";
        default:                                return "📢";
    }
}

// Queue = oldest first. Dequeuing is what marks them as read.
// Complexity: O(n)
void showAndClear(AppState& app, int userId) {
    User* u = app.getUser(userId);
    if (u == nullptr) return;
    if (u->notifications.empty()) { std::cout << "  No new notifications.\n"; return; }
    while (!u->notifications.empty()) {
        Notification n = u->notifications.dequeue();
        std::cout << "  " << iconFor(n.type) << " [" << Utils::formatTime(n.timestamp) << "] " << n.text << "\n";
    }
}

} // namespace Notify
