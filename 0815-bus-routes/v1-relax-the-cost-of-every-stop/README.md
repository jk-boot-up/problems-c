# 815. Bus Routes — v1: Relax the cost of every stop

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/bus-routes/)

## Problem

`routes[i]` lists the stops that bus `i` repeats forever. Starting at stop `source`, return the fewest buses you must take to reach stop `target`,
or `-1`.

**Example**
```
routes = [[1,2,7],[3,6,7]], source = 1, target = 6                          → 2
routes = [[7,12],[4,5,15],[6],[15,19],[9,12,13]], source = 15, target = 12  → -1
```

**Constraints**
* up to `500` routes, `sum(routes[i].length) <= 10^5`

## Approach: Relax the cost of every stop

> Repeat: for each bus, its cheapest stop plus one bus is an upper bound for all its stops, until nothing changes.

**Bellman–Ford style.** Keep `cost[stop]`, the fewest buses to get there. For each route, find the cheapest stop on it; every other stop on the
route costs at most one bus more. Repeat full rounds until no cost drops. There can be at most one round per bus.

* Time: **O(B · L)** — `B` rounds over all `L` route entries.
* Space: **O(L)** — a cost per stop.

## Project layout

| Path | Contents |
|------|----------|
| `src/bus_routes.h` | Interface, with who frees what |
| `src/bus_routes.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_bus_routes.c` | Tests |
| `tests/test.h`, `tests/mem_check.h` | Tiny test framework and leak check |
| `animation/index.html` | Animated walkthrough with spoken narration |
| `HOW_TO_RUN.md`, `.html`, `.pdf` | How to run this project, step by step |

## Build and test

Step-by-step guide: [Markdown](HOW_TO_RUN.md), [HTML](HOW_TO_RUN.html) or [PDF](HOW_TO_RUN.pdf).

This folder is a standalone project. It needs only `make` and a C11 compiler (GCC or Clang).

```bash
make test
```

The tests run with the address and undefined-behaviour sanitizers, and fail if the code leaks memory.

## Animation

Open [`animation/index.html`](animation/index.html) in a browser. It has three tabs:

* **Problem:** the statement and the key idea.
* **Walkthrough:** pick a scenario and press **Play**. Each step is animated and read aloud by your browser's speech
  engine (use the 🔊 *Narration* button to turn the voice on or off; Amy reads unless you choose another voice from the list). Keys: space = play/pause, ← / → = step, 1–9 = scenario.
* **Complexity:** time and space cost, plotted against the common growth curves, and compared with the other approaches.

Switch between Light, Medium and Dark themes in the header.

## Other approaches

* [v2-bfs-over-buses](../v2-bfs-over-buses/README.md): BFS over buses (`O(L)` time, `O(L)` space)
