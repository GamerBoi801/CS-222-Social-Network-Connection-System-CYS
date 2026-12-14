# Zeeshany: Personal Guide (P4, Posts, Feed, UI & Report)

> **Your branch:** `p4-ui`  ·  **Find your work:** `grep -rn "TODO(P4)" include src`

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

## 4. Your role: P4, Posts, Feed, Notifications, Undo, UI & Report

You own **everything the user actually sees and touches**: the coloured console, every menu, posts, the feed, likes, trending posts, the notification inbox, **Undo** and the audit log. You also **compile the final report**. At the end, your menus are where everyone's work comes together, so you'll see bugs first. Report them to the owner rather than fixing other people's files.

### 4.1 Your files
| File | TODOs | What it is |
|---|---|---|
| `src/ui/Console.cpp` (header `include/ui/Console.h`) | 11 | Colours, headers, safe input reading |
| `src/core/Post.cpp` (header `include/core/Post.h`) | 8 | Post object: like/unlike, edit, print, file line |
| `src/services/PostService.cpp` | 8 | Create/edit/delete/like, my posts, **feed**, **trending** |
| `src/services/NotificationService.cpp` | 3 | Push, unread count, show inbox |
| `src/services/UndoManager.cpp` | 3 | Undo stack: record, undo, peek |
| `src/services/AuditLog.cpp` | 3 | Append-only log + "last N lines" |
| `src/ui/Menu.cpp` (header `include/ui/Menu.h`) | 10 | All screens: main, user, admin, friends, posts, feed, search, profile, settings, notifications |
| `src/main.cpp` | – | Already wired; keep it small |
| `docs/` | – | Final Word report, screenshots |

```bash
grep -rn "TODO(P4)" include src
```

### 4.2 Dependencies
- **Console** and **AuditLog** need nothing from anyone. **Start there on Day 2.**
- `Post` needs P2's `SinglyLinkedList` (likes) and `Utils`.
- `PostService` needs P2's `DoublyLinkedList` (each user's `postIds` timeline), P3's `Sorting::mergeSort` (feed) and P1's `MaxHeap` (trending).
- **Notifications** use P2's `ArrayQueue` (inside `User`). **Undo** uses P2's `LinkedStack`.
- **Menus** call **everyone's** services. Write them as each service lands; until then, show `printInfo("not ready yet")` for that option.

### 4.3 Task list, in order

#### A. Console (`src/ui/Console.cpp`): Day 2
| Function | Do |
|---|---|
| `enableAnsiOnWindows()` | `#ifdef _WIN32`: `GetStdHandle(STD_OUTPUT_HANDLE)`, `GetConsoleMode`, add `ENABLE_VIRTUAL_TERMINAL_PROCESSING`, `SetConsoleMode`. No-op elsewhere. (Without it, teammates on Windows see `\033[...` garbage instead of colours) |
| `clearScreen()` | `std::cout << "\033[2J\033[H";` |
| `printHeader(title)` | a boxed, coloured title (`====` lines above and below) |
| `printSuccess/Error/Info` | GREEN `✔`, RED `✘`, CYAN `•`, then `RESET` |
| `readInt(prompt, min, max)` | **loop** until a valid int in range. On bad input: `std::cin.clear(); std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');` After a good read, also ignore the rest of the line |
| `readLine(prompt)` | `std::getline`, then `Utils::trim`. **Careful mixing `>>` and `getline`**: the leftover `'\n'` makes the next `getline` return empty. Ignoring the rest of the line in `readInt` fixes this |
| `readPassword(prompt)` | like `readLine`; optional: hide the input (termios on Linux, `_getch` on Windows) |
| `confirm(prompt)` | ask `(y/n)`, true for y/Y |
| `pause()` | "Press Enter to continue…" and wait |

**Rule: the UI must never crash on bad input.** Type letters, huge numbers and empty lines into every prompt and make sure nothing breaks.

#### B. AuditLog (`src/services/AuditLog.cpp`): Day 3
- `init(path)`: store the path.
- `log(userId, action, details)`: open with `std::ios::app`, write `"<formatTime(now)> | user=<id> | <ACTION> | <details>\n"`.
- `printLastN(n)`: read line by line into a **`LinkedQueue<std::string>`**; whenever its size exceeds `n`, **dequeue the oldest**. Print what's left. This gives the last n lines in **O(n) memory** even if the file has a million lines (a nice viva point).

#### C. Post (`src/core/Post.cpp`): Day 4
| Function | Do | Complexity |
|---|---|---|
| `like(uid)` | if `hasLiked(uid)` → false; else `likedBy.pushFront(uid)`, `likeCount++` | O(L) because of `hasLiked` |
| `unlike(uid)` | `likedBy.remove(uid)`; if removed, `likeCount--` | O(L) |
| `hasLiked(uid)` | `likedBy.contains(uid)` | O(L) |
| `edit(text)` | replace the text | |
| `markDeleted()` | `deleted = true` (posts are never really removed: id = index) | O(1) |
| `print(app/author)` | a card like `┌ Ali Khan · 2026-12-13 15:59 · #12` / the text / `└ ♥ 3 likes` | |
| `serialize()` | `id\|authorId\|timestamp\|likeCount\|deleted\|likedBy\|text`; `likedBy` as `"3,7,9"` (empty if none); **escape the text** with `Utils::escapeField` | |
| `deserialize(line)` | the reverse; split likedBy on `,` and `like()` each id; `nullptr` on a bad line. **Agree the format with Umar (P2)**, since his Storage calls this | |

#### D. Notifications (`src/services/NotificationService.cpp`): Day 5
- `push(app, to, type, from, refId, text)`: build a `Notification` (timestamp = `Utils::nowEpoch()`), `user->addNotification(n)` (an `ArrayQueue` inside User).
- `unreadCount`: `user->notifications.size()` (0 for an invalid user).
- `showAndClear`: **dequeue and print** each one, oldest first (it's a queue), with the time and an icon per type (👋 request, ✅ accepted, ❤ like, 📢 system).

#### E. Undo (`src/services/UndoManager.cpp`): Day 5–6
- `record(app, uid, type, target)`: `user->undoStack.push(Action{type, target, nowEpoch()})` (a `LinkedStack`).
- `undoLast(app, uid)`: pop and **reverse** it:

  | Action | Undo by |
  |---|---|
  | `SendRequest` | `Friends::cancelRequest(app, uid, target)` |
  | `AcceptRequest` | `app.graph.removeEdge(uid, target)` |
  | `Unfriend` | `app.graph.addEdge(uid, target)` |
  | `CreatePost` | mark the post deleted + remove it from `postIds` |
  | `LikePost` | `post->unlike(uid)` |

  **IMPORTANT:** call the graph/post functions **directly**, NOT the service functions that call `Undo::record` again. Otherwise undoing pushes a *new* action and you get an infinite undo loop.
- `peekLast`: if not empty, `out = peek()`, return true (the menu shows "Undo: unfriend Sara?").

*Viva:* why is undo a **stack**? (Last in, first out: you undo the most recent action first.)

#### F. PostService (`src/services/PostService.cpp`): Days 6–8
| Function | Do | Complexity |
|---|---|---|
| `createPost` | reject empty or > 280 chars; `id = posts.size()`; `posts.pushBack(new Post(id, author, text, nowEpoch()))`; `author->postIds.pushFront(id)` (newest first in the `DoublyLinkedList`); `Undo::record(CreatePost)`; AuditLog; return id | O(1) |
| `editPost` | **author only** | |
| `deletePost` | author **or admin**; `markDeleted()`, `postIds.remove(id)` | O(p) |
| `likePost` | only your own or **friends'** posts (`graph.areFriends`); `post->like`; notify the author (not when you like your own); `Undo::record(LikePost)` | |
| `unlikePost` | `post->unlike` | |
| `userPosts(uid, out)` | walk `postIds` front → back (already newest first), skipping deleted ones | O(p) |
| `buildFeed(uid, limit, out)` | own posts + every friend's posts, **newest first**, at most `limit`. Simple version: collect all ids into one `DynamicArray`, then `Sorting::mergeSort` by timestamp descending, then take the first `limit`. **Bonus (good viva material):** each friend's list is already sorted, so a k-way merge with a heap gives O(N log F) | O(N log N) |
| `trending(k, out)` | push every non-deleted post into a `MaxHeap` ordered by `likeCount` (ties: newer first), pop `k`. O(n log n). **Bonus:** a size-k min-heap gives O(n log k) | O(n log n) |

#### G. Menus (`src/ui/Menu.cpp`): Days 8–12 (integration)
Menus **only read input, call services and print**. **No logic here.** If you need a calculation, it belongs in a service (ask its owner, or add it to your own service).

**`runMainMenu`**: loop:
```
==============  GIKI CONNECT  ==============
Featured: @sara                 ← featuredUsers.next() (circular list, rotates each time)
1. Login   2. Register   0. Save & Exit
```
- Login → `Auth::login`; print a clear message for **each** `LoginResult` (NoSuchUser / WrongPassword "2 tries left" / LockedOut / Banned); on Success → `runAdminMenu` or `runUserMenu` depending on `isAdmin()`.
- Register → username, display name, password **twice** (must match) → `Auth::registerUser`.

**`runUserMenu`**: header `Hi Ali | 🔔 3 | 📨 1` (unread notifications, pending requests):
`1 Feed  2 My posts  3 Friends  4 Search users  5 Notifications  6 Profile settings  7 Undo last action  0 Logout`

**`friendsMenu`**: `1 My friends (A–Z)  2 Pending requests (list + accept/reject the next one)  3 Send request (by username)  4 Unfriend  5 People you may know (top 5 + mutual count)  6 Mutual friends with…  7 How am I connected to…?` (print `Ali → Sara → Ahmed → Hina (3 degrees)`)

**`postsMenu`**: `1 New post  2 My posts  3 Edit  4 Delete`
**`feedScreen`**: `buildFeed` (10 per page); like/unlike by post id, next page, back.
**`searchScreen`**: type a prefix → `Search::autocomplete` results → pick one → `viewProfile`. Also search by city.
**`viewProfile(id)`**: **push the id onto `currentUser->profileHistory`** (an `ArrayStack`) so **Back** pops to the previous profile. Show the profile card, friend count, mutual friends with you, their posts. Options: add friend, view their friends, Back.
**`profileSettings`**: edit display name / bio / city, change password.
**`notificationsScreen`**: `Notify::showAndClear`, then `pause()`.

**`runAdminMenu`**: `1 All users (sorted)  2 View profile  3 Ban/unban  4 Delete user  5 Network stats  6 Suspicious accounts  7 Trending posts  8 Sorting benchmark  9 Export network (.dot)  10 Audit log (last 20)  0 Logout`
Use `Console::confirm` before ban/delete.

### 4.4 Testing your part
There are no unit tests for UI/services yet. Do both of these:
1. **Manual test script.** Keep `docs/test_plan.md` with steps + expected results (login fails → message; like a friend's post → their notification appears; undo the like → count goes back; and so on). Paste results/screenshots into the report.
2. **Optional unit tests:** ask Shahmeer to add a `tests/test_services.cpp` target to the Makefile/CMake, then `CHECK` that `createPost` rejects empty/281-char text, `like` twice returns false, the feed is newest first, and undo reverses a like.

Every screen: try **letters where numbers are expected, empty input, out-of-range ids, a deleted user's id**. Nothing may crash.

### 4.5 Your report duties
**(a) Your own sections:** Posts + likes (singly list), timeline (doubly list), feed (merge sort; mention the heap k-way merge idea), trending (max-heap), notifications (circular queue), undo (linked stack), profile Back (array stack), audit log (append-only file + queue tail), console UI design.

**(b) Compiling the report (you're the editor):**
1. Get the **Word template** from the course and set up the headings by Day 12.
2. Collect each owner's section by **Day 15** (set a deadline in the group chat).
3. Shared sections: features list + user permission mapping (user vs admin), feature → DSA requirement table (PLAN.md §1), the graph explanation + `network.png` (from Shahmeer), the **time-complexity table** (collect every `// Complexity:` line: `grep -rn "Complexity:" include src`), benchmark results (from Roshan), the security design, the GitHub link + **contribution table** (GitHub → Insights → Contributors screenshot).
4. **Screenshots** of every main screen (main menu, feed, friends, path, admin stats, benchmark). Take them during the Day 14 run-through.
5. Check that it reads as one document (same fonts, numbering, consistent names).

### 4.6 Viva questions to prepare (P4)
- Why is undo a stack and the notification inbox a queue?
- How does Undo avoid recording the undo itself?
- Why does `like` cost O(L)? How would you make it O(1)? (A HashMap/set of likers.)
- How is the feed built? Complexity? How could it be faster? (Each friend's list is already sorted → k-way merge with a heap.)
- Trending with a max-heap: complexity? Why is a size-k min-heap better?
- Why does a post's timeline use a **doubly** linked list?
- How does "last N lines of the audit log" use O(N) memory?
- `>>` vs `getline`: what's the leftover-newline bug and how did you fix it?
- How does the Back button work (array stack of profile ids)?
- Walk me through what happens, layer by layer, when a user presses "Accept request".

### 4.7 Suggested schedule
| Day | Do | Example commit |
|---|---|---|
| 1 | Clone, branch, team-table commit | `docs: add Zeeshany to team table` |
| 2 | Console: colours, headers, safe readInt/readLine | `feat(console): safe readInt rejects bad input` |
| 3 | AuditLog | `feat(audit): last-N lines via queue` |
| 4 | Post: like/unlike/edit/print/serialize → PR | `feat(post): like with duplicate check` |
| 5 | Notifications + Undo record/peek | `feat(notify): inbox as circular queue` |
| 6 | Undo undoLast; PostService create/edit/delete | `feat(undo): reverse last action without re-recording` |
| 7 | Like/unlike, userPosts, buildFeed | `feat(feed): own + friends' posts, newest first` |
| 8 | Trending → PR; main menu (login/register) | `feat(trending): top-k posts by likes via max-heap` |
| 9–10 | User menu, friends menu, posts, feed screens | `feat(ui): friends menu with connection path` |
| 11–12 | Search, profile + Back, settings, admin menu | `feat(ui): profile history Back via stack` |
| 13–14 | **Full demo run-through with the team**, screenshots, bad-input testing | `fix(ui): handle empty input on search` |
| 15–18 | Compile the report; viva practice | `docs: final report` |

### 4.8 Done when
- [ ] `grep -rn "TODO(P4)" include src` prints nothing
- [ ] The whole demo script (PLAN.md §10) runs start to finish without a crash
- [ ] Bad input on every prompt is handled gracefully
- [ ] Undo works for all 5 action types
- [ ] The report is complete, with every member's section, screenshots, the complexity table and the contribution table
- [ ] You can explain the layer-by-layer flow of any menu action
