# GIKI Connect

A C++ social networking system that models users and friendships as a graph, letting users connect, post and discover new friends through mutual-connection suggestions and shortest-path search, while admins manage accounts and all data is saved to files.

CS-222 Data Structures & Algorithms semester project, GIKI, Fall 2026. Every data structure is implemented from scratch (no STL containers).

## Build & run

```bash
make            # Linux / macOS / Git Bash  (Windows MinGW: mingw32-make)
./giki_connect
make tests      # run the unit tests
```

or with CMake:

```bash
cmake -S . -B build && cmake --build build
./build/giki_connect
```

Run from the repo root so the program finds `data/`. On first run it loads the demo network from `data/seed/` (log in as `admin` / `admin123` or `ali` / `ali12345`).

Render the exported network graph (admin menu → Export) with Graphviz:

```bash
dot -Tpng network.dot -o docs/network.png
```

## Docs

- [`PLAN.md`](PLAN.md): features, architecture, ownership, timeline, viva prep
- [`CLAUDE.md`](CLAUDE.md): coding rules (also read by Claude Code)

## Team

| Member | Reg # | Module |
| --- | --- | --- |
| Shahmeer | | P1: Graph & algorithms |
| Umar | 2025643 | P2: Core data structures & storage |
| Roshan | | P3: Users, auth & admin |
| Zeeshan | | P4: Posts, feed & UI |

# CS-222-Social-Network-Connection-System-CYS
