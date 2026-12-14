#pragma once
// =====================================================================
//  Undo  -  per-user undo of the last action (LinkedStack<Action>)
//  Owner : P4
// =====================================================================
#include "services/AppState.h"

namespace Undo {

void record(AppState& app, int userId, ActionType type, int targetId);
bool undoLast(AppState& app, int userId);          // false if nothing to undo
bool peekLast(const AppState& app, int userId, Action& out);

} // namespace Undo
