#pragma once
// =====================================================================
//  Notify  -  push messages into a user's inbox queue
//  Owner : P4
// =====================================================================
#include <string>
#include "services/AppState.h"

namespace Notify {

void push(AppState& app, int toUserId, NotificationType type, int fromUserId, int refId, const std::string& text);
int  unreadCount(const AppState& app, int userId);
void showAndClear(AppState& app, int userId);   // print inbox front->rear, then empty it

} // namespace Notify
