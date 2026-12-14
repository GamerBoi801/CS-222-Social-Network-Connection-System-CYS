# CLAUDE.md: instructions for Claude Code (and any AI helper) in this repo

## What this project is
**GIKI Connect**: a C++17 console social network for the CS-222 Data Structures & Algorithms semester project at GIKI.
Users and friendships are a graph; users connect, post, get friend suggestions and find connection paths; admins moderate and see stats; everything persists to text files.
The grade comes from **hand-implementing data structures and using them together**, plus a viva where students must explain every line. Read `PLAN.md` for features, ownership and data formats.

## Build & test
```bash
make                 # builds ./giki_connect
make tests           # builds and runs ./test_ds and ./test_graph
make clean
# or: cmake -S . -B build && cmake --build build && ctest --test-dir build
```
Always make sure `make` and `make tests` still build after a change. Tests are expected to fail only for functions that are still `TODO`.

## Hard rules (these protect the grade)
1. **No STL containers or algorithms.** Forbidden: `vector`, `list`, `forward_list`, `deque`, `stack`, `queue`, `priority_queue`, `map`, `unordered_map`, `set`, `unordered_set`, `array`, `std::sort`, `std::find`, `std::function`.
   Allowed: `<string>`, `<iostream>`, `<fstream>`, `<sstream>`, `<cstdlib>`, `<cctype>`, `<ctime>`, `<chrono>`, `<random>`, `<limits>`, `<stdexcept>`, `<utility>` (`std::swap`, `std::move`), `<cmath>`.
   Use our own types from `include/ds/` and `include/algo/` instead.
2. **Headers are the team contract.** Do not change a public signature in `include/` (names, parameters, return types) unless the user explicitly asks; if a change seems needed, say so and explain why instead of doing it. Private helpers may be added.
3. **Stay in scope.** Each stub is tagged `TODO(P1)`…`TODO(P4)` for its owner. Implement only the functions the user asks for. Don't "helpfully" fill in other members' TODOs: each member must have their own commits and be able to explain their own code.
4. **Keep the `// Complexity:` comment above every function accurate.** If the implementation differs from the target, update the comment and mention it.
5. **Raw pointers, manual memory.** `new`/`delete` with clear ownership (documented in comments). Node-based containers have copying deleted on purpose (Rule of Three); don't re-enable shallow copies.
6. **Respect the AppState invariants** (see `include/services/AppState.h`): user id == vertex id == index in `users`; deleted users stay as `nullptr` / inactive vertices; a username is in `usernameIndex`, `sortedUsers` and `usernameTrie` exactly when the user exists.
7. **Layering:** `ui → services → core/graph → ds/algo`. Menus (`src/ui/`) only read input and print; all logic goes in `services/`. Lower layers never include higher ones.

## Style
- C++17, 4-space indent, braces on the same line.
- `PascalCase` classes/structs, `camelCase` functions and variables, `UPPER_CASE` constants.
- Services are free functions in a namespace (`Friends::sendRequest`), taking `AppState&` first.
- Return `bool`/`-1` for expected failures (user not found, duplicate). Throw (`std::out_of_range`, `std::underflow_error`) only for programmer errors inside data structures. The UI must never crash on bad input.
- Write **plain-English comments explaining *why*** for anything non-obvious (rotations, circular indices, BFS parent array). Students will be asked about it in the viva.
- Replace the `TODO(P#)` comment with a short description when a function is done; keep the `// Complexity:` line.

## When implementing a TODO
1. Read the TODO comment: it states the intended algorithm and target complexity.
2. Implement it with our own data structures, and handle edge cases (empty, single element, invalid id, duplicates).
3. Add or extend a `CHECK` in `tests/` for it.
4. Build + run the tests.
5. Summarise what you did in 2–3 sentences the student can reuse in the report, including the complexity.

## Git
- Never commit to `main` directly; owners work on `p1-graph`, `p2-ds`, `p3-users`, `p4-ui`.
- Small commits, conventional messages: `feat(graph): BFS shortestPath`, `fix(hashmap): ...`, `test(...)`, `docs: ...`.
- Don't batch a whole module into one commit. The grade requires work spread across days and members.
- Never commit build outputs or `data/*.txt` / `audit.log`.

## Key files
| Path | What |
|---|---|
| `include/core/Types.h` | Shared enums/structs (Notification, FriendRequest, Action, LoginResult) |
| `include/services/AppState.h` | All in-memory state + invariants |
| `include/services/Storage.h` | File formats |
| `include/graph/Graph.h` | Friendship graph + algorithms |
| `data/seed/*.csv` | Demo network loaded on first run |
