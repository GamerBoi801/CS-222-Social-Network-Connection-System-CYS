# Shahmeer: Personal Guide (P1, Graph & Algorithms + Repo Owner)

> **Your branch:** `p1-graph`  ·  **Find your work:** `grep -rn "TODO(P1)" include src`
>
> ⚠️ **Do section 4 (Step 0: create the repo) FIRST, before anyone else can clone.**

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

## 4. Step 0, Shahmeer only: create the repo (Day 1, before anyone else)

You are the **repo owner and integration lead**. The others can't start until this is done.

### 4.1 Make `final_project/` its own repo
The folder currently sits inside the bigger `DSA/` class repo. Detach it first:
```bash
# take final_project out of the parent DSA repo's staging area (deletes nothing)
cd ~/Documents/GIKI/sem3/DSA
git restore --staged final_project
echo "final_project/" >> .gitignore

# create the new repo
cd final_project
git init -b main
mv ccv/CLAUDE.md . && rmdir ccv          # Claude Code only reads CLAUDE.md from the project root
```

### 4.2 Fix `.gitignore` (right now it only has `.ccv/`)
Replace its contents with:
```gitignore
# build outputs
giki_connect
test_ds
test_graph
*.exe
*.o
build/
cmake-build-*/

# runtime data (seed/ is committed, the rest is generated)
data/*.txt
data/audit.log
data/*.tmp
network.dot

# editors / OS
.vscode/
.idea/
.DS_Store

# don't commit the duplicate boilerplate zip
giki-connect.zip
```

### 4.3 First commit and push
1. On GitHub create an **empty** repo called `giki-connect` (no README, no .gitignore, or it will conflict).
2. Then:
```bash
git add .
git status                                   # check: no binaries, no zip
git commit -m "chore: initial project scaffold"
git remote add origin https://github.com/<your-username>/giki-connect.git
git push -u origin main

# create the four branches and push them
for b in p1-graph p2-ds p3-users p4-ui; do git branch $b; done
git push origin p1-graph p2-ds p3-users p4-ui
git switch p1-graph
```

### 4.4 Configure GitHub
- **Settings → Collaborators → Add people:** Umar, Roshan, Zeeshany (they must accept the email invite).
- **Settings → Branches → Add rule for `main`:** tick *Require a pull request before merging* (1 approval). This stops accidental pushes to `main`.
- Post the repo link in the group chat, together with these guide files.

### 4.5 Your ongoing integration-lead duties
- Review and merge PRs quickly (same day if possible) so nobody waits on `main`.
- Once a week, run a full `make && make tests && ./giki_connect` on `main` and report what's broken.
- Watch the **commit graph** (GitHub → Insights → Contributors). If someone has had no commits for 3+ days, nudge them. It hurts the whole team's 40%.
- Keep the PLAN.md timeline updated and write the **submission date** in it.

---

## 5. Your role: P1, Graph & Algorithms

You own the **heart of the project**: the friendship graph and every "social" algorithm (mutual friends, suggestions, shortest path, communities) plus the friend-request service that connects them to users.

### 5.1 Your files
| File | TODOs | What it is |
|---|---|---|
| `include/ds/MaxHeap.h` | 5 | Binary max-heap on top of `DynamicArray` |
| `src/graph/Graph.cpp` (header `include/graph/Graph.h`) | 18 | Adjacency-list graph + BFS, DFS, suggestions, stats, Graphviz export |
| `src/services/FriendService.cpp` (header `include/services/FriendService.h`) | 9 | Friend requests (queue), accept/reject, unfriend, wrappers |
| `tests/test_graph.cpp` + the `maxHeap` test in `tests/test_ds.cpp` | – | Your tests |

```bash
grep -rn "TODO(P1)" include src
```

### 5.2 What you depend on (and what to do while waiting)
You use **P2's** `DynamicArray`, `SinglyLinkedList`, `ArrayQueue`, `ArrayStack`, `HashMap`, and **P3's** `Sorting::mergeSort` (for `listFriends`).
- **Days 1–4:** P2 is still writing those. You **can write all your code now** against the headers (they are the contract); it compiles even if the tests fail.
- Do **MaxHeap first**: it only needs `DynamicArray::pushBack/popBack/swap/operator[]`.
- Once P2 merges `DynamicArray` + `SinglyLinkedList` into `main`, run `git merge origin/main` and your graph tests start passing.
- If you're blocked for too long, **pair with Umar** (sit together, he types). Don't write his code for him: the commits must be his.

### 5.3 Task list, in order

#### A. MaxHeap (`include/ds/MaxHeap.h`): Day 2
Array layout: parent of `i` is `(i-1)/2`, children are `2i+1` and `2i+2`. `cmp(a, b)` returns true when `a < b`.
| Function | Do | Complexity |
|---|---|---|
| `siftUp(i)` | while `i > 0` and `cmp(heap[parent(i)], heap[i])`: swap, `i = parent(i)` | O(log n) |
| `siftDown(i)` | find the larger of the two children (if they exist); if it's bigger than `heap[i]`, swap and continue from there | O(log n) |
| `push(v)` | `heap.pushBack(v); siftUp(size-1)` | O(log n) |
| `pop()` | throw `std::underflow_error` if empty; save `heap[0]`, move last to 0, `popBack`, `siftDown(0)`, return saved | O(log n) |
| `top()` | throw if empty; return `heap[0]` | O(1) |

Commits: `feat(heap): siftUp and push`, `feat(heap): siftDown and pop`, `test(heap): ordering and underflow`.

#### B. Graph basics (`src/graph/Graph.cpp`): Days 3–4
| Function | Do | Complexity |
|---|---|---|
| `~Graph()` | `delete` every `SinglyLinkedList*` in `adj` | O(V) |
| `addVertex()` | `adj.pushBack(new SinglyLinkedList<int>())`, `active.pushBack(true)`, return new index | O(1) amortised |
| `isValid(v)` | `v >= 0 && v < adj.size() && active[v]` | O(1) |
| `addEdge(u,v)` | reject invalid, `u == v`, already friends; push `v` into `adj[u]` **and** `u` into `adj[v]`; `edges++` | O(deg u) |
| `removeEdge(u,v)` | remove from both lists; `edges--` if it existed | O(deg u + deg v) |
| `areFriends(u,v)` | search the **smaller** of the two lists (that's the trick to explain) | O(min(deg u, deg v)) |
| `degree(v)` | `adj[v]->size()` or 0 | O(1) |
| `neighbors(v)` | `adj[v]` or `nullptr` | O(1) |
| `removeVertex(v)` | for each friend `f`: remove `v` from `adj[f]`, `edges--`; clear `adj[v]`; `active[v] = false` (**don't** remove the slot; ids must not shift) | O(Σ friends' degrees) |

Commits: one per 1–2 functions: `feat(graph): addVertex and isValid`, `feat(graph): addEdge with duplicate check`, `feat(graph): areFriends scans the smaller list`, `feat(graph): removeVertex keeps ids stable` …

#### C. Graph algorithms: Days 5–7 (the most viva-heavy part of the whole project)
**`mutualFriends(u, v, out)`**: O(deg u + deg v) average
Put all of `u`'s friends into a `HashMap<int,bool> seen`, then walk `v`'s friends and push every one that's in `seen`.
*Why hash:* the naive double loop is O(deg u × deg v).

**`suggestFriends(u, k, out, mutualCounts)`**: "People you may know"
1. `HashMap<int,int> count`. For each friend `f` of `u`, for each friend `g` of `f`: skip if `g == u` or `areFriends(u, g)`; otherwise `count[g]++`.
2. Make a small struct `{int count; int id;}` and a comparator (higher count wins; tie → **smaller id** wins, so the output is deterministic). Push every candidate into a `MaxHeap`.
3. Pop up to `k`: `out.pushBack(id)`, `mutualCounts.pushBack(count)`.
Complexity: O(Σ deg(f) + m log m), m = number of candidates.

**`shortestPath(src, dst, path)`**: BFS, O(V + E)
1. `DynamicArray<int> parent` (all −1), `DynamicArray<bool> visited`, `ArrayQueue<int> q`.
2. Enqueue `src`, mark visited. Loop: dequeue `x`; if `x == dst` stop; for each unvisited neighbour `y`: `visited[y] = true`, `parent[y] = x`, enqueue.
3. Not reached → return `false`.
4. Rebuild: push `dst, parent[dst], …, src` onto an `ArrayStack<int>`, then pop everything into `path` (so it reads src → dst).
*Viva:* BFS explores in "rings" of distance 1, 2, 3…, so the first time it reaches `dst` is along a shortest path (unweighted graph). DFS does not guarantee that.

**`degreesOfSeparation(src, dst)`**: `shortestPath` → `path.size() - 1`, or −1.

**`dfsRec` + `connectedComponents(componentOf)`**: recursive DFS, O(V + E)
- Fill `componentOf` with −1 for **every** vertex (inactive ones too).
- For each active, unvisited `v`: `dfsRec(v, visited, componentOf, nextId++)`.
- `dfsRec`: mark visited, `componentOf[v] = id`, recurse on unvisited friends.
- Return the number of components (= "communities" in the admin stats).

**`mostConnected()`**: active vertex with max degree (−1 if none). O(V)
**`isolatedVertices(out)`**: every active vertex with degree 0. O(V)

**`exportDot(filePath, names)`**: write a Graphviz file (format in the TODO comment). Write each edge **once** (only when `u < v`). Render with `dot -Tpng network.dot -o docs/network.png`. This image goes in the report and the demo.

#### D. FriendService (`src/services/FriendService.cpp`): Days 8–11
These need P3's `User` and P4's `Notify`/`Undo`/`AuditLog`. You can write them against the headers; they'll work once those are merged.
| Function | Do |
|---|---|
| `sendRequest(from, to)` | reject: same user, invalid/banned, already friends, already pending (either direction; optional: if `to` already asked `from`, auto-accept). Enqueue a `FriendRequest` on **to's** `incomingRequests` (a `LinkedQueue`, FIFO), `from->incrementRequestsSent()`, `Notify::push(...FriendRequest...)`, `Undo::record(from, SendRequest, to)`, `AuditLog::log` |
| `hasPendingRequest(from, to)` | `forEach` over to's queue looking for `from`. O(pending) |
| `cancelRequest(from, to)` | `incomingRequests.removeIf(r.fromUserId == from)` on `to` |
| `respondToNextRequest(user, accept)` | **dequeue the OLDEST** request (FIFO). accept → `graph.addEdge`, `sender->incrementRequestsAccepted()`, notify sender (`RequestAccepted`), `Undo::record(user, AcceptRequest, sender)`. reject → drop it. AuditLog both. `false` if the queue is empty |
| `unfriend(user, friend)` | `graph.removeEdge`, `Undo::record(user, Unfriend, friend)`, AuditLog |
| `listFriends(user, out)` | copy neighbours into `out`, then `Sorting::mergeSort` by username A–Z. O(d log d) |
| `mutualFriends`, `suggestions`, `connectionPath` | thin wrappers: validate ids, call the graph; `suggestions` skips banned users |

### 5.4 Tests to write (`tests/test_graph.cpp`)
The existing tests cover structure, mutual friends + suggestions, paths, components. **Add**:
- `addEdge` rejects self-loops and duplicates; `edgeCount` stays correct.
- `shortestPath` to self (`src == dst` → path `[src]`, 0 degrees) and to an unreachable vertex (false, −1).
- `suggestFriends` tie-break: two candidates with equal counts → the smaller id first.
- `removeVertex` then `connectedComponents`: the deleted vertex keeps component −1.
- MaxHeap: push 1000 random ints, pop them all, check they come out in non-increasing order; `pop()` on empty throws.

### 5.5 Your report section
For **Graph**, **MaxHeap** and **FriendService** write: purpose → why this DS → key operations with Big-O → a screenshot. Must include:
- **Adjacency list vs matrix:** O(V + E) vs O(V²) memory; social graphs are sparse.
- The diagram from PLAN.md §3 (or the Graphviz PNG).
- The BFS path rebuild (parent array + stack), with a worked example on the demo network.
- How suggestions are ranked (count map + heap) and the tie-break rule.
- Why friend requests are a **queue** (fairness: oldest first).
- The table: areFriends / mutual / suggestions / path / components with complexities.

### 5.6 Viva questions to prepare (P1)
- Why adjacency list and not a matrix? What's the memory of each?
- Why BFS (not DFS) for the shortest path? What would DFS give you?
- Walk through BFS on the demo graph from Ali to Hina: what's in the queue at each step?
- Why rebuild the path with a stack?
- Why does `areFriends` scan the *smaller* list?
- Mutual friends: why a hash set, and what's the complexity without it?
- Heap: index formulas for parent/children; why are push and pop O(log n)? Why is a heap better than sorting all candidates when you only need the top k?
- What does `removeVertex` do, and why don't we shift ids?
- Recursive DFS: what's on the call stack? What happens on a 100,000-vertex chain (stack overflow) and how would you fix it (iterative DFS with our stack)?

### 5.7 Suggested schedule
| Day | Do | Example commit |
|---|---|---|
| 1 | Create the repo, branches, invite the team | `chore: initial project scaffold` |
| 2 | MaxHeap complete + tests | `feat(heap): siftUp and push` |
| 3 | Graph: ctor/dtor, addVertex, isValid, degree, neighbors | `feat(graph): vertex management` |
| 4 | addEdge, removeEdge, areFriends, removeVertex | `feat(graph): areFriends scans the smaller list` |
| 5 | mutualFriends, suggestFriends | `feat(graph): suggestions via count map + max-heap` |
| 6 | shortestPath, degreesOfSeparation | `feat(graph): BFS shortestPath with parent array` |
| 7 | DFS components, mostConnected, isolated, exportDot | `feat(graph): recursive DFS communities` |
| 8–9 | FriendService send/cancel/pending/respond | `feat(friends): FIFO request queue` |
| 10–11 | unfriend, listFriends, wrappers, extra tests | `test(graph): unreachable path and tie-break` |
| 12–14 | **Integration:** merge everyone's PRs, full run-through, fix bugs, export `network.png` | `fix(...)` |
| 15–18 | Report sections + viva practice (quiz each other on *all* modules) | `docs: graph section` |

### 5.8 Done when
- [ ] `grep -rn "TODO(P1)" include src` prints nothing
- [ ] `./test_graph` shows **0 failed**, and the `maxHeap` test in `./test_ds` passes
- [ ] In the app: send request → accept → friends list → suggestions → "How am I connected to hina?" all work
- [ ] `docs/network.png` exists
- [ ] Every function has an accurate `// Complexity:` line
- [ ] You can explain BFS, DFS, the heap and suggestions on a whiteboard without notes
