# Umar: Personal Guide (P2, Core Data Structures & Storage)

> **Your branch:** `p2-ds`  ·  **Find your work:** `grep -rn "TODO(P2)" include src`
>
> ⚠️ **You are on the critical path: everyone needs DynamicArray, SinglyLinkedList and HashMap by Day 4.**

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

## 4. Your role: P2, Core Data Structures & Storage

You build the **foundation everyone stands on**. Every other member's code uses your `DynamicArray`, linked lists, stacks, queues and `HashMap`. **You are on the critical path:** until your structures work, the others can write code but can't test it. Finishing the DS library quickly (Days 2–5) is the single most important thing for the team.

You also own **file handling** (saving and loading everything) and the **seed data** that builds the demo network on first run.

### 4.1 Your files
| File | TODOs | What it is |
|---|---|---|
| `include/ds/DynamicArray.h` | 11 | Growable array (our `vector`) |
| `include/ds/SinglyLinkedList.h` | 7 | Graph adjacency lists, post likes |
| `include/ds/DoublyLinkedList.h` | 11 | User's post timeline |
| `include/ds/CircularLinkedList.h` | 5 | "Featured user" carousel |
| `include/ds/ArrayStack.h` | 4 | Profile "Back", BFS path rebuild |
| `include/ds/LinkedStack.h` | 4 | Undo |
| `include/ds/ArrayQueue.h` | 5 | Circular queue: notifications, BFS frontier |
| `include/ds/LinkedQueue.h` | 6 | Friend requests, audit-log tail |
| `include/ds/HashMap.h` | 12 | Separate chaining + FNV-1a hash |
| `src/core/Utils.cpp` | 7 | Time, string helpers, split, escape |
| `src/services/AppState.cpp` | 4 | Destructor + lookup helpers |
| `src/services/Storage.cpp` | 11 | Load/save all files, seed demo data |
| `tests/test_ds.cpp` (the `// P2` tests) | – | Your tests |

```bash
grep -rn "TODO(P2)" include src
```
87 TODOs sounds like a lot, but most are 1–5 lines. The hard ones are `HashMap::rehash`, `ArrayQueue::grow`, `CircularLinkedList::remove` and `Storage`.

### 4.2 Who is waiting on you (priority order)
| Structure | Needed by | Priority |
|---|---|---|
| `DynamicArray` | **everyone** | **Day 2, do this first** |
| `SinglyLinkedList` | P1 (graph), P4 (likes) | Day 2–3 |
| `HashMap` | P1 (mutual/suggestions), P3 (usernameIndex) | Day 3–4 |
| `ArrayQueue`, `ArrayStack` | P1 (BFS), P4 (notifications, Back) | Day 4 |
| `LinkedQueue`, `LinkedStack` | P1 (requests), P4 (undo, audit log) | Day 4–5 |
| `DoublyLinkedList`, `CircularLinkedList` | P4 (timeline), P3 (featured) | Day 5 |
| `Utils` | everyone (time, split, escape) | Day 5–6 |
| `AppState`, `Storage` | the full app | Days 6–11 |

**Open a PR after each structure** (or after every 2 small ones) so others get it immediately. Don't sit on everything until Day 5.

### 4.3 Task list, in order

#### A. DynamicArray (`include/ds/DynamicArray.h`): Day 2
Fields: `T* data`, `int count`, `int cap`.
| Function | Do | Complexity |
|---|---|---|
| `grow(newCap)` (private) | `new T[newCap]`, copy the first `count` elements, `delete[]` the old buffer, update `data` and `cap` | O(n) |
| copy constructor | allocate your **own** buffer and copy elements (deep copy, Rule of Three) | O(n) |
| `operator=` | guard `if (this == &other) return *this;`, free your buffer, deep copy | O(n) |
| `pushBack(v)` | if `count == cap` → `grow(cap == 0 ? 4 : cap * 2)`; `data[count++] = v` | O(1) amortised |
| `popBack()` | throw `std::out_of_range` if empty; `count--` | O(1) |
| `insertAt(i, v)` | check `0 <= i <= count`, grow if full, shift `[i..count-1]` right by one (**loop from the end backwards**), place `v` | O(n) |
| `removeAt(i)` | check range, shift `[i+1..count-1]` left | O(n) |
| `operator[]` | throw `std::out_of_range` if `i < 0 \|\| i >= count` | O(1) |
| `indexOf(v)` | linear search, −1 if absent | O(n) |
| `swap(i, j)` | `std::swap(data[i], data[j])` | O(1) |
| `clear()` | `count = 0` (keep the buffer) | O(1) |

*Viva:* why is doubling **amortised O(1)**? (Copies total 4 + 8 + 16 + … < 2n, so the average per push is constant.) Why not grow by +1? (That's O(n²) total.)

Commits: `feat(dynamic-array): grow and pushBack with doubling`, `feat(dynamic-array): deep copy (rule of three)`, `feat(dynamic-array): insertAt/removeAt`, `test(dynamic-array): copy independence and bounds`.

#### B. SinglyLinkedList: Day 2–3
Fields: `head`, `tail`, `count`. **Every** function must keep `head`, `tail` and `count` correct, including when the list becomes empty or has one node.
| Function | Do | Complexity |
|---|---|---|
| `pushFront(v)` | new node → head; if the list was empty, `tail = head` | O(1) |
| `pushBack(v)` | new node after tail; if empty, `head = tail = node` | O(1) (that's why we keep `tail`) |
| `popFront()` | false if empty; delete head; if it becomes empty, `tail = nullptr` | O(1) |
| `remove(v)` | remove the **first** match; track `prev`; fix `head` if removing the first node, `tail` if removing the last | O(n) |
| `contains(v)` | walk | O(n) |
| `forEach(fn)` | call `fn(node->data)` head → tail | O(n) |
| `clear()` | delete every node; reset `head`, `tail`, `count` | O(n) |

#### C. HashMap (`include/ds/HashMap.h`): Days 3–4 (the second most important file you own)
Separate chaining: `Entry** buckets` (array of linked-list heads), `bucketCount`, `count`.
| Function | Do |
|---|---|
| `hashKey(string)` | **FNV-1a 64-bit:** `h = 14695981039346656037ULL; for each byte c: h ^= c; h *= 1099511628211ULL;` |
| `hashKey(int)` | `(unsigned long long)key * 2654435761ULL` (Knuth's multiplicative mixing) |
| `indexFor(key)` | `(int)(hashKey(key) % bucketCount)` |
| constructor | `buckets = new Entry*[bucketCount]`, all `nullptr` |
| destructor | free every entry in every chain, then `delete[] buckets` |
| `put(k, v)` | key exists → update value. Else push a new `Entry` at the **chain head**, `count++`. If `count / (double)bucketCount > 0.75` → `rehash(bucketCount * 2)` |
| `rehash(n)` | allocate `n` buckets; walk every old chain and **move** each existing `Entry` node into its new bucket (relink the pointers, don't allocate new entries); `delete[]` the old array |
| `get(k, out)` | find it, copy the value into `out`, return true |
| `contains(k)` | find it |
| `remove(k)` | unlink with a `prev` pointer, `delete`, `count--` |
| `forEach(fn)` | `fn(key, value)` for every entry |
| `clear()` | delete all entries, keep the bucket array |

*Viva:* what's a collision? (Two keys, same bucket.) Chaining vs open addressing. Load factor = n / buckets; above 0.75 the chains get long, so we double and rehash. Average O(1), worst O(n) when everything collides. Why must rehash recompute every index? (`% bucketCount` changed.)

Tests to add: put 10,000 keys (forces many rehashes), check all are still found; update an existing key doesn't change `size()`; remove the head / middle / tail of a chain.

#### D. Stacks and queues: Day 4
**ArrayStack:** `grow` (double, start at 4), `push` (`arr[++topIndex] = v`), `pop` (`return arr[topIndex--]`, throw `std::underflow_error` if empty), `peek`.

**LinkedStack:** `push` (new node points to the old top), `pop` (unlink + delete, return data; throw if empty), `peek`, `clear`.

**ArrayQueue (circular):** the one examiners love to ask about.
- `enqueue`: grow if full; `arr[rearIdx] = v; rearIdx = (rearIdx + 1) % cap; count++`
- `dequeue`: throw if empty; `v = arr[frontIdx]; frontIdx = (frontIdx + 1) % cap; count--`
- `grow`: allocate double; copy **in queue order** (`arr[(frontIdx + i) % cap]` for `i = 0..count-1`) into positions `0..count-1`; then `frontIdx = 0`, `rearIdx = count`
- `forEach`: visit `count` elements starting at `frontIdx`, wrapping with `% cap`
- *Viva:* why circular? (A plain array queue wastes the front slots after dequeues.) Full vs empty: we keep a `count`, so `count == cap` means full and `count == 0` means empty. Why can't `grow` just `memcpy` the array? (The elements wrap around the end.)

**LinkedQueue:** `enqueue` at tail, `dequeue` from head (**set `tail = nullptr` when it becomes empty**, the classic bug), `peek`, `forEach`, `removeIf(pred)` (remove the first match: used to cancel a friend request), `clear`.

Test the wrap-around: enqueue 3, dequeue 2, enqueue 10 (forces wrap + grow), then dequeue all and check the order.

#### E. DoublyLinkedList + CircularLinkedList: Day 5
**Doubly:** `pushFront`, `pushBack`, `popFront`, `popBack` (O(1) **because** of `prev`; mention this in the viva), `remove(v)` (relink `prev->next` and `next->prev`, handle head/tail), `contains`, `front`, `back`, `forEach` (head → tail), `forEachReverse` (tail → head), `clear`.

**Circular** (keeps `tail` and a `cursor`; `tail->next` is the head):
- `insert(v)`: empty → node points to itself; else insert after tail and make it the new tail. If `cursor` is null, set it.
- `remove(v)`: handle a single node (list becomes empty), removing the tail (update tail), and **the cursor pointing at the removed node** (move it forward).
- `contains(v)`: loop **once** around (stop when you're back at the start, or it loops forever).
- `next()`: return the cursor's data and advance it (the home-screen carousel calls this each time).
- `clear()`: **break the ring first** (`tail->next = nullptr`), then delete like a normal list.

#### F. Utils (`src/core/Utils.cpp`): Day 5–6
| Function | Do |
|---|---|
| `nowEpoch()` | `(long long)std::time(nullptr)` |
| `formatTime(epoch)` | `std::localtime` + `std::strftime(buf, sizeof buf, "%Y-%m-%d %H:%M", tm)` |
| `toLower(s)` | `std::tolower` on each char (cast to `unsigned char` first) |
| `trim(s)` | remove leading/trailing space, `\t`, `\r`, `\n` (**`\r` matters**: Windows line endings break parsing) |
| `split(line, delim, out)` | clear `out`; **keep empty fields**: `"a\|\|b"` → `["a", "", "b"]`, otherwise an empty bio shifts every column after it |
| `escapeField(s)` | `\` → `\\`, `\|` → `\p`, newline → `\n` (so user text can't break the file format) |
| `unescapeField(s)` | the reverse; read char by char, and on `\` look at the next char |

Test: `unescapeField(escapeField(x)) == x` for strings containing `|`, `\`, newlines and `\p`.

#### G. AppState (`src/services/AppState.cpp`): Day 6
- `~AppState()`: `delete` every non-null `User*` in `users` and every non-null `Post*` in `posts` (AppState **owns** them).
- `getUser(id)`: `users[id]` if `0 <= id < users.size()`, else `nullptr`.
- `findUser(name)`: `usernameIndex.get(Utils::toLower(name), id)` → `getUser(id)`.
- `getPost(id)`: in range **and not deleted**, else `nullptr`.

#### H. Storage (`src/services/Storage.cpp`): Days 7–11
File formats (from PLAN.md §5, `|`-separated, `#` = comment line):
```
users.txt        id|username|displayName|bio|city|hash|salt|isAdmin|isBanned|createdAt|failed|sent|accepted
posts.txt        id|authorId|timestamp|likeCount|deleted|likedBy(3,7,9)|text
friendships.txt  u|v              (each edge once, u < v)
requests.txt     fromId|toId|timestamp
```
`User::serialize/deserialize` (P3) and `Post::serialize/deserialize` (P4) turn **one line** into an object. **You** handle files, ordering and rebuilding every index.

| Function | Do |
|---|---|
| `loadAll(app)` | if `data/users.txt` doesn't exist → return `false` (main then calls `seedDemoData`). Otherwise load **in this order:** users → posts → friendships → requests (each needs the previous) |
| `loadUsers` | for each non-comment, non-empty line: `User::deserialize`. Users can be **missing** (deleted ids), so `while (users.size() < user->getId()) { users.pushBack(nullptr); graph.addVertex(); }`. Then push the user, `graph.addVertex()`, and **rebuild every index**: `usernameIndex.put`, `sortedUsers.insert`, `usernameTrie.insert`, and `featuredUsers.insert` if not banned. Deleted gaps must also be **inactive** in the graph (`removeVertex`) |
| `loadPosts` | `Post::deserialize`, `posts.pushBack`; if not deleted, `author->postIds.pushFront(id)` (loading in id order + pushFront keeps newest first) |
| `loadFriendships` | each `u\|v` → `graph.addEdge(u, v)` |
| `loadRequests` | each line → enqueue a `FriendRequest` on the **receiver's** `incomingRequests` |
| `saveAll(app)` | call the 4 savers. Write each to `<file>.tmp` first, then `std::rename` it over the real file, **so a crash mid-save can't corrupt the data** (good viva point) |
| `saveUsers` | a `#` header line, then `serialize()` for every non-null user |
| `savePosts` | **every** post, deleted ones too (so ids stay = index) |
| `saveFriendships` | for each vertex `u`, each friend `v` with `u < v` → `u\|v` (each edge once) |
| `saveRequests` | for each user, `forEach` over `incomingRequests` → `from\|to\|timestamp` |
| `seedDemoData(app)` | read `data/seed/users.csv` (skip the header), `Auth::registerUser` for each; read `seed/friendships.csv` and `graph.addEdge` by username (look up ids with `findUser`); optionally create a few posts; then `saveAll` |

**Test it end to end:** run the app → register/post/befriend → exit → check `data/*.txt` by eye → restart → everything is still there. Delete `data/*.txt` to re-seed. Also try a bio containing `|` and a newline.

### 4.4 Tests to write (`tests/test_ds.cpp`, the `// P2` sections)
Extend `dynamicArray`, `linkedLists`, `stacksAndQueues`, `hashMap` with:
- DynamicArray: copy is independent (change the copy, the original is unchanged); `operator[]` out of range throws; `insertAt(size)` works.
- SinglyLinkedList: remove the only element → `head == tail == nullptr`; remove the tail, then `pushBack` still works.
- Circular: `next()` cycles back to the start; remove the node the cursor points at.
- ArrayQueue wrap-around + grow (see D). LinkedQueue `removeIf`. Stacks: `pop()` on empty throws.
- HashMap: 10,000 keys, update, remove from the head/middle/tail of a chain.
- Utils: split with empty fields; escape/unescape round trip.

### 4.5 Your report section
For each structure write: purpose → why this DS → operations with Big-O → where it's used. Must include:
- Amortised analysis of doubling (DynamicArray, ArrayStack, ArrayQueue).
- A circular-queue diagram showing `front`/`rear` wrapping, plus the full/empty condition.
- Why the doubly list allows O(1) `popBack` and the singly list doesn't.
- HashMap: chaining diagram, FNV-1a, load factor 0.75, rehash.
- File formats, the escaping scheme, the write-to-tmp-then-rename trick, and the load order.

### 4.6 Viva questions to prepare (P2)
- Why is `pushBack` amortised O(1)? What if you grew by +10 each time?
- What's the Rule of Three? What breaks if `DynamicArray` had a shallow copy? (Double `delete[]` → crash.)
- Circular queue: what are `front` and `rear`? Show the index math. How do you tell full from empty?
- Singly vs doubly list: what does `prev` buy you, and what does it cost?
- How does your hash map handle collisions? What's the load factor, and why rehash? Worst case?
- Why FNV-1a? Why multiply int keys by 2654435761?
- How does the circular linked list's `clear()` avoid an infinite loop?
- Why do we save deleted posts? Why load users before friendships?
- What happens if the program crashes while saving?

### 4.7 Suggested schedule
| Day | Do | Example commit |
|---|---|---|
| 1 | Clone, branch, team-table commit | `docs: add Umar to team table` |
| 2 | DynamicArray complete → **PR immediately** | `feat(dynamic-array): grow and pushBack with doubling` |
| 3 | SinglyLinkedList → PR; start HashMap | `feat(sll): pushBack O(1) with tail pointer` |
| 4 | HashMap → PR; ArrayStack, ArrayQueue | `feat(hashmap): rehash at load factor 0.75` |
| 5 | LinkedStack, LinkedQueue, Doubly, Circular → PR | `feat(queue): circular array queue wrap-around` |
| 6 | Utils, AppState | `feat(utils): split keeps empty fields` |
| 7–8 | Storage: loadUsers, saveUsers, posts | `feat(storage): atomic save via tmp + rename` |
| 9–10 | friendships, requests, loadAll order | `feat(storage): load order users->posts->edges` |
| 11 | seedDemoData; full restart test | `feat(storage): seed demo network on first run` |
| 12–14 | Integration bugs, extra tests | `test(hashmap): 10k keys survive rehash` |
| 15–18 | Report + viva practice | `docs: data structures section` |

### 4.8 Done when
- [ ] `grep -rn "TODO(P2)" include src` prints nothing
- [ ] All `// P2` tests in `./test_ds` pass (0 failed in your sections)
- [ ] Fresh clone → `make run` seeds the demo network; exit → restart keeps all data
- [ ] No memory leaks on exit (optional check on Linux: `valgrind ./test_ds`)
- [ ] You can draw the circular queue and the hash map with chains on a whiteboard from memory
