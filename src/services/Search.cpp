// Search  -  Owner: P3
#include "services/Search.h"
#include "algo/Searching.h"
#include "core/Utils.h"

namespace Search {

// TODO(P3): usernameIndex.get(Utils::toLower(username)). Return the id or -1.
// Complexity: O(1) average
int byUsername(const AppState& app, const std::string& username) {
    return -1;
}

// TODO(P3): app.usernameTrie.autocomplete(Utils::toLower(prefix), out, limit).
// Complexity: O(L + results)
void autocomplete(const AppState& app, const std::string& prefix, int limit, DynamicArray<std::string>& out) {
}

// TODO(P3): Linear scan over users comparing lowercase city (good contrast with the O(1) hash lookup in the report).
// Complexity: O(n)
void byCity(const AppState& app, const std::string& city, DynamicArray<int>& out) {
}

} // namespace Search
