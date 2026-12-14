# GIKI Connect: Project Plan

**Course:** CS-222 Data Structures & Algorithms (Fall 2026), GIKI
**Team:** 4 members (fill in names + reg numbers below)
**One-liner:** A C++ social networking system that models users and friendships as a graph, letting users connect, post and discover new friends through mutual-connection suggestions and shortest-path search, while admins manage accounts and all data is saved to files.

| Role | Name | Reg # | GitHub | Owns |
|---|---|---|---|---|
| **P1** |Shahmeer  |2025624 | | Graph + algorithms, MaxHeap, FriendService, repo owner / integration lead |
| **P2** |Umar | | | Core DS library, HashMap, Utils, AppState, Storage (file handling) |
| **P3** |Roshan | | | User, AVL tree, Trie, Sorting, Searching, Auth, Search, Admin |
| **P4** |Zeeshany | | | Post, PostService (feed/trending), Notifications, Undo, AuditLog, Console UI, Menus, report compilation |

---

## 1. Marking scheme → where we score

| Weight | Component | Our plan |
|---|---|---|
| 40% | Form, documentation (Word template), GitHub | Commits from **all 4**, spread over **many days**. Report sections written by each module owner |
| 40% | Coding: combined use of DSA concepts | Every item on the list is hand-written and actually *used* by a feature (table below) |
| 20% | Viva | Everyone must be able to explain **every** module, not just their own |

### Concept coverage (examiner checklist)

| Required concept | Where it lives | Feature that uses it |
|---|---|---|
| Arrays + sorting/searching | `DynamicArray`, `Sorting.h`, `Searching.h` | Everything; sorted lists; benchmark |
| Singly linked list | `SinglyLinkedList` | Graph adjacency lists, post likes |
| Doubly linked list | `DoublyLinkedList` | User's post timeline |
| Circular linked list | `CircularLinkedList` | "Featured user" carousel on the home screen |
| Stack (array) | `ArrayStack` | Profile "Back" navigation, BFS path rebuild |
| Stack (linked list) | `LinkedStack` | Undo last action |
| Queue (array, circular) | `ArrayQueue` | Notification inbox, BFS frontier |
| Queue (linked list) | `LinkedQueue` | Friend requests (FIFO), audit-log tail |
| Recursion | AVL insert/delete/traversal, Trie collect/remove, DFS, merge sort, quick sort, recursive binary search | |
| Sorting | Bubble, insertion, merge, quick | Friends A-Z, feed by time, benchmark |
| Trees | `AVLTree`, `Trie`, `MaxHeap` | Sorted users, autocomplete, suggestions/trending |
| Graphs | `Graph` | Friendships, BFS path, DFS communities, suggestions |
| Hash map | `HashMap` (chaining, FNV-1a) | username→id, mutual/suggestion counting |
| File handling | `Storage`, `AuditLog` | Persistent data, append-only log |
| Classes with nodes | Every container has a `Node` class | |
| Time complexity | A `// Complexity:` comment on every function + benchmark table | Report section |

---

## 2. Features

### User
- Register / login / logout (salted hash, lockout after 3 wrong passwords), edit profile, change password
- Search users with **autocomplete** (Trie), search by city
- Send / accept / reject friend requests (**queue**, FIFO), unfriend, friend list sorted A-Z
- **Mutual friends**, **People you may know** (friends-of-friends ranked by mutual count, max-heap)
- **"How am I connected to X?"**: shortest chain via BFS, e.g. `Ali → Sara → Ahmed → Hina (3 degrees)`
- Create / edit / delete / like posts; **feed** of own + friends' posts, newest first
- Notification inbox (requests, accepts, likes)
- **Undo** last action (stack), **Back** between profiles (stack)

### Admin
- All users sorted A-Z (AVL in-order), view any profile
- Ban / unban / delete (delete cascades through every structure)
- Network stats: users, friendships, posts, communities (DFS), most-connected, isolated, avg friends
- Suspicious accounts (≥10 requests sent and <20% accepted)
- Trending posts (heap)
- Sorting + searching benchmark (timed table, goes into the report)
- Export the network to Graphviz → PNG for the demo
- View the audit log (last N lines)

### App-wide
- Auto load on start / save on exit; demo network seeded from `data/seed/` on first run
- Audit log of every action; coloured console UI

---

## 3. How the graph works

- Each user's **id = graph vertex = index in `AppState::users`**.
- Friendship = **undirected edge**, stored in both adjacency lists (`SinglyLinkedList<int>`).
- An edge is created **only when a request is accepted**: request → receiver's queue → accept → `addEdge(u, v)`.
- Deleted users become **inactive vertices** (ids never shift).

```
0=Ali 1=Sara 2=Ahmed 3=Zain 4=Hina
adj[0] → 1 → 3      adj[1] → 0 → 2      adj[2] → 1 → 4      adj[3] → 0      adj[4] → 2
```

| Question | Algorithm | Complexity |
|---|---|---|
| Friends? | scan smaller list | O(min(dᵤ, dᵥ)) |
| Mutual friends | hash-set intersection | O(dᵤ + dᵥ) |
| Suggestions | friends-of-friends count + max-heap | O(Σ d(f) + m log m) |
| Connection path | BFS + parent array + stack | O(V + E) |
| Communities | recursive DFS components | O(V + E) |

Adjacency list instead of a matrix: social graphs are sparse, so memory is O(V + E) instead of O(V²).

---

## 4. Project structure

```
giki-connect/
├── CLAUDE.md                 rules for Claude Code / AI helpers
├── PLAN.md                   this file
├── README.md                 build + run
├── CMakeLists.txt  Makefile
├── include/                  HEADERS = THE CONTRACT (don't change signatures without telling the team)
│   ├── ds/                   our data structures (header-only templates, + Trie)
│   ├── algo/                 Sorting.h, Searching.h
│   ├── core/                 Types.h (shared structs/enums), Utils.h, User.h, Post.h
│   ├── graph/                Graph.h
│   ├── services/             AppState.h + one file per feature area
│   └── ui/                   Console.h, Menu.h
├── src/                      .cpp implementations (same folders)
├── tests/                    test_ds.cpp, test_graph.cpp (tiny CHECK() harness)
├── data/seed/                demo users + friendships (committed)
├── data/*.txt                runtime save files (git-ignored)
└── docs/                     Word report, screenshots, network.png
```

**Layering rule:** `ui → services → core/graph → ds/algo`. Lower layers never include higher ones. Menus contain no logic.

### File ownership

| File(s) | Owner |
|---|---|
| `include/ds/DynamicArray.h`, `*LinkedList.h`, `ArrayStack.h`, `LinkedStack.h`, `ArrayQueue.h`, `LinkedQueue.h`, `HashMap.h` | P2 |
| `core/Utils.*`, `services/AppState.*`, `services/Storage.*` | P2 |
| `graph/Graph.*`, `ds/MaxHeap.h`, `services/FriendService.*`, `tests/test_graph.cpp` | P1 |
| `ds/AVLTree.h`, `ds/Trie.*`, `algo/*`, `core/User.*`, `services/Auth.*`, `services/Search.*`, `services/Admin.*` | P3 |
| `core/Post.*`, `services/PostService.*`, `NotificationService.*`, `UndoManager.*`, `AuditLog.*`, `ui/*`, `main.cpp` | P4 |
| `core/Types.h`, `services/AppState.h`, all headers' **signatures** | Whole team |

Every stub is marked `// TODO(P#):` with what to do and the target complexity. Find yours with:
```bash
grep -rn "TODO(P1)" include src      # replace P1 with your id
```

---

## 5. Data files (`data/`, `|`-separated, `#` = comment)

```
users.txt        id|username|displayName|bio|city|hash|salt|isAdmin|isBanned|createdAt|failed|sent|accepted
posts.txt        id|authorId|timestamp|likeCount|deleted|likedBy(3,7,9)|text
friendships.txt  u|v              (each edge once, u < v)
requests.txt     fromId|toId|timestamp
audit.log        2026-12-13 15:59 | user=3 | LOGIN | ok
```
Free text is escaped (`|` → `\p`, newline → `\n`) by `Utils::escapeField`.

---

## 6. Timeline

> Submission: **two weeks before finals**. Write the exact date here: `________`

| Phase | When | Goal | Done when |
|---|---|---|---|
| 0. Setup | Day 1 | Repo created by P1, everyone cloned, all 4 push a first commit, read the headers together | `make` builds on all 4 laptops |
| 1. Foundations | Days 2–5 | **P2 finishes the DS library first** (everyone depends on it). P1: Graph. P3: AVL, Trie, Sorting. P4: Console, Post, AuditLog | `test_ds` / `test_graph` mostly pass |
| 2. Features | Days 6–11 | P1: FriendService. P2: Storage + seeding. P3: Auth, Search, Admin. P4: PostService, Notify, Undo, Menus | Can register, log in, add friends, post, see feed |
| 3. Integration | Days 12–14 | Full run-through, fix bugs, admin features, Graphviz demo, benchmark numbers | Fresh clone → `make run` → full demo works |
| 4. Report + viva | Days 15–18 | Word report from the template, screenshots, complexity table, viva rehearsal | Report submitted, everyone can explain everything |

**Before your DS is ready**, others can still write their logic against the header (it's the contract) and test later.

---

## 7. Git workflow (40% of the grade depends on this)

- `main` is always buildable. Work on your own branch: `p1-graph`, `p2-ds`, `p3-users`, `p4-ui`.
- Commit **small and often**: one function or a fix per commit. Aim for **at least 3–4 commit days per week each**.
- Messages: `feat(graph): BFS shortestPath`, `fix(hashmap): rehash lost entries`, `test(avl): rotation cases`, `docs: complexity table`.
- Open a pull request → one teammate skims it → merge. Pull `main` daily.
- **Never** commit build output or `data/*.txt` (see `.gitignore`).

---

## 8. Report (Word template) and who writes what

Each owner writes, for each of their structures/features: **purpose → why this DS → key operations with Big-O → a screenshot**. P4 merges them into the template. The shared sections:
- Users & feature list (section 2 above), feature → requirement breakdown, user permission mapping
- Graph explanation with the diagram from section 3
- Time complexity table (collect every `// Complexity:` comment) + benchmark results
- Security design (salt + hash, lockout, audit log, suspicious detector) and its limits (real systems use bcrypt/Argon2)
- GitHub link + contribution table

---

## 9. Viva prep: likely questions

- Why an adjacency list and not a matrix? Why BFS (not DFS) for the shortest path?
- What happens to the AVL tree when you insert sorted usernames? Show an LR rotation.
- How does your hash map handle collisions? What's the load factor and why rehash?
- Why is the friend-request queue FIFO? Why is undo a stack?
- Circular-queue index math: what are `front`, `rear`, and the full vs empty condition?
- Merge vs quick sort: stability, worst case, extra memory. Show the benchmark table.
- Trie autocomplete complexity? Why is it better than scanning all usernames?
- What does deleting a user touch (cascade), and what's its complexity?
- Why salt passwords? What does the lockout protect against?

---

## 10. Demo script (≈5 minutes)

1. Start the app → demo network loads → featured-user carousel
2. Log in as `ali` → feed → like a post → notification appears for its author
3. Search `"sa"` → autocomplete → open Sara's profile → mutual friends → Back
4. People you may know → send a request → undo it
5. "How am I connected to hina?" → path printed
6. Log in as `admin` → stats (communities, isolated `lonely`) → suspicious accounts → benchmark → export the graph → show `network.png`
7. Exit → restart → the data is still there
