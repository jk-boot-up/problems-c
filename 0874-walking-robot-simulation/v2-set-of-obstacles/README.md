# 874. Walking Robot Simulation — v2: Set of obstacles

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Simulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/walking-robot-simulation/)

## Problem

A robot starts at `(0, 0)` facing north. Command -2 turns left, -1 turns right, and 1 to 9 walks that many steps, stopping in front of an obstacle. Return the largest squared distance from the origin ever reached.

**Example**
```
[4,-1,3], no obstacles          → 25
[4,-1,4,-2,4], obstacle (2, 4)  → 65
```

**Constraints**
* up to `10^4` commands and obstacles; an obstacle on the origin only blocks later returns

## Approach: Set of obstacles

> Walk step by step and look up the next cell in a hash set.

**Constant time per step.** Pack both coordinates into one `long long` key and store all obstacles. Directions are numbered clockwise, so turning is an addition modulo 4.

* Time: **O(c + b)** — `c` commands with up to 9 steps, `b` obstacles.
* Space: **O(b)** — the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/walking_robot.h` | Interface, with who frees what |
| `src/walking_robot.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_walking_robot.c` | Tests |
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

* [v1-sorted-obstacles-per-line](../v1-sorted-obstacles-per-line/README.md): Sorted obstacles per line (`O((c + b) log b)` time, `O(b)` space)
