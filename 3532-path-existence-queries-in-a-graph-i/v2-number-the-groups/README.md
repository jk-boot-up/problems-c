# 3532. Path Existence Queries in a Graph I — v2: Number the groups

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Union Find &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/path-existence-queries-in-a-graph-i/)

## Problem

Nodes `i` and `j` are connected if `|nums[i] - nums[j]| <= maxDiff`; `nums` is sorted. For each query `[u, v]`, return whether a path exists between `u` and `v`.

**Example**
```
nums = [1,3], maxDiff = 1, [[0,0],[0,1]]                     → [true,false]
nums = [2,5,6,8], maxDiff = 2, [[0,1],[0,2],[1,3],[2,3]]     → [false,false,true,true]
```

**Constraints**
* up to `10^5` nodes and queries

## Approach: Number the groups

> In the sorted array, two neighbours with a large gap separate everything on both sides.

**Groups are ranges.** If the gap between two neighbours is larger than `maxDiff`, no edge can jump over it. Otherwise, both are in the same group. So one pass numbers the groups, and a query compares two numbers.

* Time: **O(n + q)** — one pass, then one comparison per query.
* Space: **O(n)** — the group numbers.

## Project layout

| Path | Contents |
|------|----------|
| `src/path_existence.h` | Interface, with who frees what |
| `src/path_existence.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_path_existence.c` | Tests |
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

* [v1-union-find](../v1-union-find/README.md): Union-Find (`O((n + q) · α(n))` time, `O(n)` space)
