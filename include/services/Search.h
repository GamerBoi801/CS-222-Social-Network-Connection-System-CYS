#pragma once
// =====================================================================
//  Search  -  user lookup and autocomplete
//  Owner : P3
// =====================================================================
#include <string>
#include "services/AppState.h"

namespace Search {

int  byUsername(const AppState& app, const std::string& username);   // id or -1 (HashMap)
void autocomplete(const AppState& app, const std::string& prefix, int limit,
                  DynamicArray<std::string>& out);                    // Trie
void byCity(const AppState& app, const std::string& city, DynamicArray<int>& out);   // linear search

} // namespace Search
