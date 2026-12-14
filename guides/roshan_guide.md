# Roshan: Personal Guide (P3, Users, Auth, Search & Admin)

> **Your branch:** `p3-users`  ·  **Find your work:** `grep -rn "TODO(P3)" include src`

Sections 1–3 are the same in every member's guide (project context, Git setup, how to implement a TODO). **Section 4 onwards is just for you.**

---

## 1. What we are building (read this first)

**GIKI Connect** is a **C++17 console social network**, our CS-222 Data Structures & Algorithms semester project.

- Users register and log in, send **friend requests**, accept or reject them, **post** short messages, **like** posts and see a **feed**.
- The app suggests **"People you may know"** (friends of friends, ranked by how many mutual friends you have).
- It answers **"How am I connected to X?"** with the shortest chain of friends, e.g. `Ali → Sara → Ahmed → Hina (3 degrees)`.
- **Admins** can ban or delete users and see network stats (communities, most-connected user, isolated users, suspicious accounts, trending posts, a sorting benchmark), and can export the network as a picture.
- Everything is **saved to text files** in `data/` and loaded again on the next start.

### How we are graded
| Weight | What | What it means for you |
|---|---|---|
| **40%** | Report (Word template) + **GitHub history** | You need **your own commits**, **small and spread over many days**. 30 commits over 10 days beats 1 giant commit. |
| **40%** | Code: **combined use of DSA concepts** | Every data structure is written **by us** (no STL containers) and **actually used** by a feature. |
| **20%** | Viva | You must explain **every line you wrote** and roughly how **everyone else's** part works. |

### The big rule: no STL containers
**Forbidden:** `vector`, `list`, `deque`, `stack`, `queue`, `priority_queue`, `map`, `unordered_map`, `set`, `unordered_set`, `array`, `std::sort`, `std::find`, `std::function`.
**Allowed:** `<string>`, `<iostream>`, `<fstream>`, `<sstream>`, `<cstdlib>`, `<cctype>`, `<ctime>`, `<chrono>`, `<random>`, `<limits>`, `<stdexcept>`, `<utility>` (`std::swap`, `std::move`), `<cmath>`.
Use **our own** types from `include/ds/` and `include/algo/` instead (`DynamicArray` instead of `vector`, `HashMap` instead of `unordered_map`, and so on).

### How the code is organised
```
include/   HEADERS = THE TEAM CONTRACT. Don't change function names/parameters/return types
           without telling the whole team in the group chat first.
  ds/        our data structures (templates, header-only) + Trie
  algo/      Sorting.h, Searching.h
  core/      Types.h (shared structs/enums), Utils.h, User.h, Post.h
  graph/     Graph.h
  services/  AppState.h (all app data) + one file per feature area
  ui/        Console.h, Menu.h
src/       the .cpp files (same folders as include/)
tests/     test_ds.cpp, test_graph.cpp: tiny CHECK() harness, no libraries needed
data/seed/ demo users + friendships, loaded on the first run
docs/      report, screenshots, network.png
```

**Layering:** `ui → services → core/graph → ds/algo`. A lower layer **never** `#include`s a higher one. Menus (`src/ui/`) only read input and print; **all logic goes in `services/`**.

### The core idea: user id = graph vertex = array index
```
AppState::users   [ Ali , Sara , Ahmed , Zain , Hina ]
index / id / vertex  0      1      2       3      4

graph adjacency lists (SinglyLinkedList<int>):
adj[0] → 1 → 3      adj[1] → 0 → 2      adj[2] → 1 → 4      adj[3] → 0      adj[4] → 2
```
- A friendship is an **undirected edge**, stored in **both** lists.
- An edge is created **only when a request is accepted**: `sendRequest` → receiver's request queue → `accept` → `graph.addEdge(u, v)`.
- A **deleted** user becomes `nullptr` in `users` and an **inactive** vertex in the graph. **Ids never shift.**
- A username is in `usernameIndex` (HashMap), `sortedUsers` (AVL) and `usernameTrie` (Trie) **exactly when** that user exists.

### Which data structure is used where
| Concept | Our class | Used by |
|---|---|---|
| Dynamic array | `DynamicArray` | Everywhere (users, posts, results) |
| Singly linked list | `SinglyLinkedList` | Graph adjacency lists, post likes |
| Doubly linked list | `DoublyLinkedList` | A user's post timeline (newest first) |
| Circular linked list | `CircularLinkedList` | "Featured user" carousel on the home screen |
| Array stack | `ArrayStack` | Profile "Back" button, BFS path rebuild |
| Linked stack | `LinkedStack` | Undo last action |
| Circular array queue | `ArrayQueue` | Notification inbox, BFS frontier |
| Linked queue | `LinkedQueue` | Friend requests (FIFO), audit-log tail |
| Hash map | `HashMap` | username → id, mutual friend counting |
| AVL tree | `AVLTree` | Users sorted A–Z |
| Trie | `Trie` | Username autocomplete |
| Max-heap | `MaxHeap` | Friend suggestions, trending posts |
| Graph | `Graph` | Friendships, BFS path, DFS communities |
| Sorting | bubble / insertion / merge / quick | Friend list A–Z, feed by time, benchmark |
| Searching | linear / binary (iterative + recursive) | Benchmark, lookups |
| Files | `Storage`, `AuditLog` | Saving/loading, action log |

### Team
| Role | Name | Owns |
|---|---|---|
| **P1** | Shahmeer | Graph + algorithms, MaxHeap, FriendService. **Repo owner / integration lead** |
| **P2** | Umar | Core DS library, HashMap, Utils, AppState, Storage (files) |
| **P3** | Roshan | User, AVL tree, Trie, Sorting, Searching, Auth, Search, Admin |
| **P4** | Zeeshany | Post, PostService (feed/trending), Notifications, Undo, AuditLog, Console UI, Menus, **report compilation** |

Every unfinished function in the code is marked `// TODO(P1)` … `// TODO(P4)` with what to do and the target complexity. **Only implement your own TODOs.** Everyone needs their own commits and must be able to explain their own code.

---

## 2. Setup: clone, branch, commit, push (do this on Day 1)

> Shahmeer creates the GitHub repo and adds everyone as a collaborator (see his guide). Accept the invite from your email / GitHub notifications first.
> Replace `<REPO_URL>` below with the link Shahmeer shares, e.g. `https://github.com/<shahmeer-username>/giki-connect.git`.

### 2.1 One-time Git setup on your laptop
```bash
git --version                                   # check Git is installed
git config --global user.name  "Your Name"
git config --global user.email "the-email-on-your-github-account"
```
> The email **must** match your GitHub account, or your commits won't count as yours on the contribution graph.

GitHub no longer accepts passwords on the command line. Either:
- install the GitHub CLI and run `gh auth login` (easiest), or
- create a **Personal Access Token** (GitHub → Settings → Developer settings → Tokens) and paste it when Git asks for a password.

### 2.2 Clone the repo
```bash
cd ~/Documents                       # or wherever you keep projects
git clone <REPO_URL>
cd giki-connect
```

### 2.3 Check that it builds
```bash
make                 # builds ./giki_connect   (Windows MinGW: mingw32-make)
make tests           # builds + runs ./test_ds and ./test_graph
```
Most tests **fail** right now. That's expected: they fail until the TODOs are written. What matters is that it **compiles**.
No `make`? Use CMake instead:
```bash
cmake -S . -B build && cmake --build build && ./build/test_ds
```

### 2.4 Switch to YOUR branch
Never work on `main` directly. Each person has a branch:

| Person | Branch |
|---|---|
| Shahmeer (P1) | `p1-graph` |
| Umar (P2) | `p2-ds` |
| Roshan (P3) | `p3-users` |
| Zeeshany (P4) | `p4-ui` |

```bash
git fetch origin
git switch p2-ds                # use YOUR branch name; this creates a local copy tracking origin
git branch                      # the * shows which branch you're on
```
If the branch doesn't exist on GitHub yet: `git switch -c p2-ds && git push -u origin p2-ds`.

### 2.5 Your first commit (Day 1)
Fill in your name and reg number in `README.md` and `PLAN.md` (the team tables), then:
```bash
git status                      # see what changed
git add README.md PLAN.md
git commit -m "docs: add <your name> to team table"
git push                        # first time on a new branch: git push -u origin <branch>
```

### 2.6 The daily loop (every working day)
```bash
# 1. Start of the day: get everyone's merged work
git switch <your-branch>
git fetch origin
git merge origin/main           # bring main into your branch (fix conflicts if any)

# 2. Find your work
grep -rn "TODO(P2)" include src      # use YOUR number

# 3. Implement ONE function (or a small group of tiny ones), then:
make && make tests              # must still compile; your tests should now pass

# 4. Commit that one piece
git add include/ds/DynamicArray.h tests/test_ds.cpp      # add specific files, not "git add ." blindly
git commit -m "feat(dynamic-array): pushBack with doubling growth"

# 5. Push
git push
```

### 2.7 Getting your work into `main` (Pull Request)
When a group of functions is done and the tests pass (e.g. "all of DynamicArray"):
1. Push your branch (`git push`).
2. On GitHub: **Pull requests → New pull request → base: `main` ← compare: `<your-branch>`**.
3. Title like `P2: DynamicArray + SinglyLinkedList`. In the description, list what's done and paste the test output.
4. Ask **one teammate** to skim it and approve. Then click **Merge**.
5. Everyone else runs `git fetch origin && git merge origin/main` on their own branch to get it.

You can also do it from the terminal: `gh pr create --base main --title "P2: DynamicArray" --body "..."`.

### 2.8 Commit message format
```
feat(scope): what you added          feat(graph): BFS shortestPath
fix(scope): what you fixed           fix(hashmap): rehash lost entries
test(scope): tests you added         test(avl): rotation cases
docs: documentation                  docs: complexity table for sorting
refactor(scope): cleanup, same behaviour
```
**Small and often.** One function, or one fix, per commit. Aim for **commits on at least 3–4 different days every week.**

### 2.9 Never commit
- Build outputs: `giki_connect`, `test_ds`, `test_graph`, `*.exe`, `build/`
- Runtime data: `data/*.txt`, `data/audit.log`, `network.dot`
(The `.gitignore` handles these. If `git status` shows them, **don't** `git add` them.)

### 2.10 If something goes wrong
| Problem | Fix |
|---|---|
| "Your branch is behind" on push | `git pull` then `git push` |
| Merge conflict | Open the file, find the `<<<<<<<` / `=======` / `>>>>>>>` markers, keep the right code, delete the markers, then `git add <file> && git commit` |
| Committed to `main` by accident (not pushed yet) | `git branch temp && git reset --hard origin/main && git switch temp`, then tell Shahmeer |
| Want to throw away uncommitted changes to one file | `git restore <file>` |
| Not sure | **Ask in the group chat before running anything with `--force` or `reset --hard`** |

---

## 3. How to implement any TODO (the same for everyone)
1. Read the `// TODO(P#)` comment: it gives the **algorithm** and the **target complexity**.
2. Write it using **our** data structures only. Handle edge cases: empty, single element, invalid id (`-1`, out of range, deleted user), duplicates.
3. **Replace** the `TODO(P#): ...` text with a short description of what the function does. **Keep** the `// Complexity:` line (update it if yours differs).
4. Add a **plain-English comment explaining *why*** for anything tricky. You'll be asked about it in the viva.
5. Add or extend a `CHECK(...)` in `tests/` for it.
6. `make && make tests`
7. Commit **just that function**.

**Error-handling convention:** return `false` / `-1` / `nullptr` for *expected* failures (user not found, duplicate). Only **throw** (`std::out_of_range`, `std::underflow_error`) for programmer errors inside data structures (e.g. `pop()` on an empty stack). **The UI must never crash on bad input.**

**Memory:** raw pointers with `new`/`delete`. Every `new` needs a matching `delete` somewhere (usually a destructor). Node-based containers have copying **deleted on purpose**; don't re-enable it.

**Using AI (Claude, ChatGPT):** allowed, but **you must understand every line you commit.** The viva is 20%, and examiners ask "why did you write this line?". Ask the AI to *explain* code, not just write it. `CLAUDE.md` in the repo already tells Claude Code our rules.

---

## 4. Your role: P3, Users, Auth, Search & Admin

You own **who the users are and how they're found**: the `User` class, secure login, the **AVL tree** (users sorted A–Z), the **Trie** (autocomplete), all the **sorting and searching** algorithms (plus a timed benchmark for the report), and the **admin** features (ban, delete with cascade, network stats, suspicious accounts, export).

Your part has the most **recursion** in the project (AVL insert/delete, Trie, merge sort, quick sort, recursive binary search), so expect plenty of viva questions on it.

### 4.1 Your files
| File | TODOs | What it is |
|---|---|---|
| `src/core/User.cpp` (header `include/core/User.h`) | 10 | User object: counters, lockout, profile card, file line |
| `include/ds/AVLTree.h` | 14 | Self-balancing BST: `sortedUsers` (username → id) |
| `src/ds/Trie.cpp` (header `include/ds/Trie.h`) | 9 | Prefix tree for username autocomplete |
| `include/algo/Sorting.h` | 6 | Bubble, insertion, merge, quick |
| `include/algo/Searching.h` | 3 | Linear, binary (iterative + recursive) |
| `src/services/Auth.cpp` | 8 | Validation, salt + hash, register, login, lockout |
| `src/services/Search.cpp` | 3 | By username (hash), autocomplete (trie), by city (scan) |
| `src/services/Admin.cpp` | 9 | List, ban/unban, delete cascade, stats, suspicious, benchmark, export |
| `tests/test_ds.cpp` (`avlTree`, `trie`, `sortingAndSearching`) | – | Your tests |

```bash
grep -rn "TODO(P3)" include src
```

### 4.2 Dependencies
- You need **P2's** `DynamicArray` (sorting, searching), `HashMap` (`usernameIndex`), `LinkedQueue`/`ArrayQueue` (inside `User`).
- **AVL, Trie, Sorting and Searching are almost self-contained.** Start with them on Day 2; Sorting just needs `DynamicArray` (P2 does that on Day 2).
- `Admin` needs P1's graph functions (`connectedComponents`, `mostConnected`, …). Do it last (Days 9–11).
- **P1 needs your `Sorting::mergeSort`** for the sorted friend list, and **P4 needs it** for the feed. Get Sorting into `main` early (by Day 4).

### 4.3 Task list, in order

#### A. Sorting (`include/algo/Sorting.h`): Days 2–3
All are templates taking `DynamicArray<T>& arr` and a comparator `cmp(a, b)` meaning "a comes before b".
| Function | Do | Complexity | Stable? |
|---|---|---|---|
| `bubbleSort` | adjacent swaps; **early-exit flag**: stop if a pass makes no swaps | O(n²), best O(n) | yes |
| `insertionSort` | take each element and shift it left into place | O(n²), best O(n) | yes |
| `merge(lo, mid, hi)` | merge two sorted halves into a temp `DynamicArray`, copy back. Use `!cmp(right, left)` to pick the left one on ties (**that's what makes it stable**) | O(n) | – |
| `mergeSortRec` / `mergeSort` | if `lo < hi`: sort left half, sort right half, merge | O(n log n) always, O(n) extra space | yes |
| `partition(lo, hi)` | **Lomuto**, pivot = `arr[hi]`: `i = lo-1`; for `j` in `lo..hi-1`: if `cmp(arr[j], pivot)` → `swap(++i, j)`; finally `swap(i+1, hi)`, return `i+1` | O(n) | – |
| `quickSortRec` / `quickSort` | `p = partition`; recurse on `lo..p-1` and `p+1..hi` | O(n log n) avg, **O(n²) worst** (sorted input + last pivot) | no |

Commits: one per algorithm, e.g. `feat(sort): bubble sort with early exit`, `feat(sort): stable merge sort`, `feat(sort): quicksort with Lomuto partition`.

#### B. Searching (`include/algo/Searching.h`): Day 3
| Function | Do | Complexity |
|---|---|---|
| `linearSearch(arr, pred)` | first index where `pred(arr[i])`, else −1 | O(n) |
| `binarySearch(arr, target, cmp)` | **iterative**, sorted array: `lo, hi, mid = lo + (hi-lo)/2` (avoids overflow); `cmp(a,b)` is "a < b"; equal = `!cmp(a,b) && !cmp(b,a)` | O(log n), O(1) space |
| `binarySearchRec` | the same, recursively | O(log n), O(log n) call stack |

#### C. AVL tree (`include/ds/AVLTree.h`): Days 4–6 (your hardest and most-asked part)
| Function | Do |
|---|---|
| `height(n)` | `n ? n->height : 0` |
| `balanceFactor(n)` | `height(left) - height(right)` |
| `updateHeight(n)` | `1 + max(height(left), height(right))` |
| `rotateRight(y)` | `x = y->left; T2 = x->right; x->right = y; y->left = T2;` update **y first, then x**; return `x` |
| `rotateLeft(x)` | mirror image |
| `rebalance(n)` | `updateHeight(n)`, then the 4 cases: **LL** (bf > 1 and left's bf ≥ 0) → rotateRight. **LR** (bf > 1 and left's bf < 0) → rotateLeft(left), then rotateRight. **RR** / **RL** are the mirror cases |
| `insertRec(node, k, v)` | null → new node, `count++`. `k < key` → go left, `k > key` → go right, equal → **update value, don't count**. Return `rebalance(node)` |
| `removeRec(node, k, removed)` | BST delete: 0 children → delete; 1 child → replace by it; 2 children → copy the **in-order successor** (`minNode(right)`) into this node and delete that from the right subtree. Return `rebalance(node)` |
| `minNode(n)` | go left until null |
| `inorder(fn)` | left → visit → right: this is how admin lists users A–Z |
| `destroyRec` | post-order delete |
| `insert`, `remove`, `find` | `root = insertRec(root, ...)` etc.; `find` can be iterative |

*Viva:* what happens to a **plain BST** when you insert sorted usernames (`a, b, c, d…`)? It becomes a linked list with O(n) search. The AVL keeps height ≤ ~1.44 log n. **Practise drawing an LR rotation by hand**; you will be asked.
The existing test inserts 1000 keys and checks `treeHeight() <= 15`. Make it pass, and add tests for each of the 4 rotation cases on 3 keys (e.g. insert 3,2,1 → LL; 1,3,2 → RL).

#### D. Trie (`src/ds/Trie.cpp`): Days 6–7
38 children per node: `a–z` → 0–25, `0–9` → 26–35, `_` → 36, `.` → 37.
| Function | Do | Complexity |
|---|---|---|
| `charToIndex` / `indexToChar` | the mapping above; −1 for invalid chars | O(1) |
| `insert(w)` | walk/create nodes, mark the last `isEnd`; false if invalid char or already present; `wordCount++` | O(L) |
| `contains(w)` | all chars exist **and** the last node `isEnd` | O(L) |
| `removeRec` + `remove(w)` | recurse down; at the end unmark `isEnd` (`removed = true`); **on the way back up** delete child nodes that have no children and aren't an end | O(L) |
| `collectRec` | DFS: if `isEnd`, push `current`; for each child: `current.push_back(c)`, recurse, `current.pop_back()` (backtracking); stop at `limit` | O(results) |
| `autocomplete(prefix, out, limit)` | lowercase, walk to the prefix node (return if missing), then `collectRec` | O(L + results) |
| `destroyRec` | post-order, null-safe | O(nodes) |

*Viva:* why is a trie better than scanning all usernames for `"sa"`? Scanning is O(n·L); the trie is O(L + k), independent of the total number of users.

#### E. User (`src/core/User.cpp`): Day 7
Small ones: `recordFailedLogin`, `resetFailedLogins`, `isLockedOut` (`failedLogins >= MAX_FAILED_LOGINS`), `incrementRequestsSent/Accepted`, `setCounters`, `addNotification` (`notifications.enqueue(n)`).
- `printProfile()`: a nice card with display name, `@username`, city, bio, joined date (`Utils::formatTime`), `[ADMIN]`/`[BANNED]` tags.
- `serialize()`: one `users.txt` line (13 fields, see PLAN.md §5). Run `displayName`, `bio`, `city` through `Utils::escapeField`.
- `deserialize(line)`: `Utils::split(line, '|', f)`; if `f.size() != 13` return `nullptr`; `new User(...)`, fill every field (`std::stoi`/`std::stoll`, `unescapeField`), return it. **Agree the exact field order with Umar (P2)**, since his Storage reads your output.

#### F. Auth (`src/services/Auth.cpp`): Day 8
| Function | Do |
|---|---|
| `isValidUsername` | 3–20 chars, only `a–z 0–9 _ .`, must start with a letter |
| `isStrongPassword` | ≥ 6 chars with ≥ 1 letter and ≥ 1 digit |
| `generateSalt` | 16 random hex chars (`std::random_device` + `std::mt19937`) |
| `hashPassword(pw, salt)` | **key stretching:** `h = hashKey(salt + pw)`; repeat 1000×: `h = hashKey(salt + std::to_string(h))`; return `h` as hex |
| `registerUser` | 1. lowercase + validate + reject duplicates (`usernameIndex.contains`). 2. `id = graph.addVertex()` (**must equal `users.size()`**). 3. `new User`, `setPassword(hash, salt)`, `setCreatedAt(nowEpoch())`, `setAdmin`. 4. `users.pushBack`, `usernameIndex.put`, `sortedUsers.insert`, `usernameTrie.insert`, `featuredUsers.insert`. 5. `AuditLog::log(id, "REGISTER", ...)`. Return id or −1 |
| `login` | not found → `NoSuchUser`; banned → `Banned`; `isLockedOut()` → `LockedOut`; wrong hash → `recordFailedLogin()` → `WrongPassword`; success → `resetFailedLogins()`, `currentUserId = id`. **Log every outcome** |
| `logout` | log, `currentUserId = -1` |
| `changePassword` | verify the old one, check the new one's strength, new salt + hash |

*Viva / report (security section):* why salt? (Same password → different hash; defeats precomputed rainbow tables.) Why 1000 iterations? (Makes brute force 1000× slower.) Why lockout after 3? (Stops online guessing.) Limits: FNV isn't a cryptographic hash; real systems use **bcrypt / Argon2**. Say this honestly in the report.

#### G. Search (`src/services/Search.cpp`): Day 8
- `byUsername`: `usernameIndex.get(toLower(name))` → id or −1. **O(1) average**
- `autocomplete`: `usernameTrie.autocomplete(toLower(prefix), out, limit)`. **O(L + k)**
- `byCity`: linear scan comparing lowercase city. **O(n)** (a deliberate contrast with the O(1) hash lookup for the report)

#### H. Admin (`src/services/Admin.cpp`): Days 9–11
| Function | Do |
|---|---|
| `listAllUsersSorted` | `sortedUsers.inorder(...)` → push ids. O(n) |
| `banUser` | can't ban admins; `setBanned(true)`; `featuredUsers.remove`; AuditLog |
| `unbanUser` | `setBanned(false)`, `resetFailedLogins()`, `featuredUsers.insert`; AuditLog |
| `deleteUser` | **CASCADE**, so the AppState invariants hold: `graph.removeVertex`, `usernameIndex.remove`, `sortedUsers.remove`, `usernameTrie.remove`, `featuredUsers.remove`, mark all their posts deleted, remove their pending requests from **other** users' queues (`removeIf`), `delete` the User, `users[id] = nullptr`; AuditLog. O(V + E + P) |
| `computeStats` | `connectedComponents` (communities), `mostConnected`, `isolatedVertices`, `edgeCount`; `averageFriends = 2E / activeUsers` (each edge counts for 2 people) |
| `printStats` | pretty print (show the **username** of the most-connected user, not its id) |
| `suspiciousAccounts` | `requestsSent >= 10` **and** `accepted / sent < 0.2` (typical spam-bot signal; thresholds tunable) |
| `runSortingBenchmark(n)` | make `n` random ints; for **each** sort, **copy** the array and time it with `std::chrono::steady_clock`; print `Algorithm \| n \| time (ms) \| expected`. Also time binary vs linear search. Run for n = 1000, 5000, 20000 → **this table goes in the report** |
| `exportNetwork` | build `names[]` (username, or `"deleted"`), `graph.exportDot`, AuditLog |

### 4.4 Tests to write (`tests/test_ds.cpp`)
- **avlTree:** each of LL/RR/LR/RL on 3 keys (check `treeHeight() == 2`); 1000 sorted inserts → height ≤ 15; remove a leaf, a 1-child node and a 2-children node; `inorder` gives sorted order; inserting a duplicate updates the value without changing `size()`.
- **trie:** `"ali"` and `"alina"` both found; prefix `"al"` returns 2; removing `"ali"` keeps `"alina"`; invalid chars rejected; `contains("al")` is false (not an end).
- **sortingAndSearching:** every sort on empty / 1 element / already sorted / reverse sorted / duplicates; merge sort **stability** (sort pairs by key, check that equal keys keep their original order); binary search finds the first, the last and a missing value.
- Optional `tests/test_auth.cpp` (ask Shahmeer to add it to the Makefile/CMake): register → login OK; 3 wrong passwords → `LockedOut`; duplicate username → −1.

### 4.5 Your report section
- AVL: why balancing matters (sorted-insert example), the 4 rotation cases with diagrams, the height bound.
- Trie: diagram of `ali / alina / ahmed`, autocomplete complexity vs scanning.
- Sorting: a table of all 4 (best/avg/worst, space, stable) + **your benchmark numbers** + a chart.
- Searching: linear vs binary, iterative vs recursive (call stack).
- **Security design:** salt + stretching, lockout, audit log, suspicious detector, and their limits.
- Admin: the delete cascade (list every structure it touches), the stats formulas.

### 4.6 Viva questions to prepare (P3)
- Insert sorted usernames into a BST vs an AVL: what happens? Draw an **LR rotation**.
- Why update heights bottom-up? Why is AVL insert O(log n)?
- AVL delete with two children: why the in-order successor?
- Trie: space cost vs speed? Why 38 children? Complexity of autocomplete?
- Merge vs quick sort: stability, worst case, extra memory. When does quicksort hit O(n²)? How would you fix it (random / median-of-three pivot)?
- Why does bubble sort's early-exit flag give O(n) on sorted input?
- Recursive vs iterative binary search: what's different in memory?
- Why salt? What's a rainbow table? Why does lockout help? Why isn't our hash production-grade?
- Deleting a user: list everything it touches and its complexity.

### 4.7 Suggested schedule
| Day | Do | Example commit |
|---|---|---|
| 1 | Clone, branch, team-table commit | `docs: add Roshan to team table` |
| 2 | Bubble + insertion sort | `feat(sort): bubble sort with early exit` |
| 3 | Merge + quick sort, searching → **PR** | `feat(sort): stable merge sort` |
| 4 | AVL: helpers + rotations | `feat(avl): left and right rotations` |
| 5 | AVL: rebalance, insert, find, inorder | `feat(avl): insert with 4-case rebalance` |
| 6 | AVL: remove, destroy, tests → PR; start Trie | `test(avl): LL/RR/LR/RL cases` |
| 7 | Trie complete; User small methods + serialize | `feat(trie): recursive remove prunes empty nodes` |
| 8 | Auth + Search → PR | `feat(auth): salted, stretched password hash` |
| 9 | Admin: list, ban/unban, delete cascade | `feat(admin): delete user cascades all indexes` |
| 10 | Stats, suspicious, export | `feat(admin): network stats via DFS components` |
| 11 | Benchmark + numbers saved for the report | `feat(admin): sorting benchmark table` |
| 12–14 | Integration bugs | `fix(...)` |
| 15–18 | Report sections + viva practice | `docs: AVL and sorting section` |

### 4.8 Done when
- [ ] `grep -rn "TODO(P3)" include src` prints nothing
- [ ] `avlTree`, `trie`, `sortingAndSearching` tests all pass
- [ ] Register → login → 3 wrong passwords → locked out works in the app
- [ ] Admin menu: sorted users, ban, delete (and the user is gone from search, autocomplete, A–Z and friends lists), stats, suspicious, benchmark, export all work
- [ ] The benchmark table for n = 1000 / 5000 / 20000 is saved for the report
- [ ] You can draw all 4 AVL rotations from memory
