// Notify  -  Owner: P4
#include "services/NotificationService.h"
#include "core/Utils.h"
#include <iostream>

namespace Notify {

// TODO(P4): Build a Notification (timestamp = Utils::nowEpoch()) and user->addNotification(n).
void push(AppState& app, int toUserId, NotificationType type, int fromUserId, int refId, const std::string& text) {
}

// TODO(P4): Return user->notifications.size() (0 if invalid user).
int unreadCount(const AppState& app, int userId) {
    return 0;
}

// TODO(P4): Dequeue and print every notification (oldest first, it's a queue), with time and icon per type.
void showAndClear(AppState& app, int userId) {
}

} // namespace Notify
