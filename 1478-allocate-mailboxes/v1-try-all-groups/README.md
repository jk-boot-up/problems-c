# 1478. Allocate Mailboxes — v1: Try all groups

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/allocate-mailboxes/)

## Problem

Place `k` mailboxes along a street with the given houses. Return the smallest possible sum of the distances from each house to its nearest mailbox.

**Example**
```
[1,4,8,10,20], k = 3  → 5
[2,3,5,12,18], k = 2  → 9
```

**Constraints**
* `1 <= k <= n <= 100`

## Approach: Try all groups

> Choose the first group, then serve the rest with one mailbox less.

**Recursion.** The distance to the median is computed anew for each group, and the same suffixes are solved repeatedly.

* Time: **O(n · 2^n)** — all ways to set the borders between groups.
* Space: **O(n)** — sorted copy and recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/allocate_mailboxes.h` | Interface, with who frees what |
| `src/allocate_mailboxes.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_allocate_mailboxes.c` | Tests |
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

* [v2-groups-of-neighbouring-houses](../v2-groups-of-neighbouring-houses/README.md): Groups of neighbouring houses (`O(k · n²)` time, `O(n²)` space)
