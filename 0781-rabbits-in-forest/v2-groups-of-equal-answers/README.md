# 781. Rabbits in Forest — v2: Groups of equal answers

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hashmap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/rabbits-in-forest/)

## Problem

Each asked rabbit tells how many other rabbits have its colour. Given the `answers`, return the smallest possible number of rabbits in the forest.

**Example**
```
[1,1,2]    → 5
[10,10,10] → 11
```

**Constraints**
* `1 <= answers.length <= 1000`, `0 <= answers[i] < 1000`

## Approach: Groups of equal answers

> Rabbits that answer x come in colour groups of x + 1; count how many groups are needed.

**Fill a group before opening the next.** A rabbit answering `x` belongs to a colour with `x + 1` rabbits. Up to `x + 1` of them can give this answer. Keep the open places per answer: if one is free, use it; otherwise open a new group, adding `x + 1` rabbits and leaving `x` places.

* Time: **O(n)** — one pass.
* Space: **O(n)** — a counter per answer.

## Project layout

| Path | Contents |
|------|----------|
| `src/rabbits_in_forest.h` | Interface, with who frees what |
| `src/rabbits_in_forest.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_rabbits_in_forest.c` | Tests |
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

* [v1-sort-and-cut-into-groups](../v1-sort-and-cut-into-groups/README.md): Sort and cut into groups (`O(n log n)` time, `O(1)` space)
