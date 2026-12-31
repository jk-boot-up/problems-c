# 2161. Partition Array According to Given Pivot — v2: Fill from both ends

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/partition-array-according-to-given-pivot/)

## Problem

Rearrange `nums`: first all numbers below `pivot`, then those equal to it, then the larger ones. Smaller and larger numbers keep their relative order.

**Example**
```
[9,12,5,10,14,3,10], pivot = 10 → [9,5,3,10,10,12,14]
[-3,4,3,2], pivot = 2           → [-3,2,4,3]
```

**Constraints**
* up to `10^5` numbers

## Approach: Fill from both ends

> Two pointers read in opposite directions, so both groups keep their order.

**One loop, two directions.** Reading from the left, write smaller numbers from the front. Reading from the right, write larger numbers from the back. Everything in between is the pivot.

* Time: **O(n)** — one loop.
* Space: **O(n)** — the result; keeping the order in place would be much slower.

## Project layout

| Path | Contents |
|------|----------|
| `src/pivot_partition.h` | Interface, with who frees what |
| `src/pivot_partition.c` | Solution |
| `tests/test_pivot_partition.c` | Tests |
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

* [v1-three-passes](../v1-three-passes/README.md): Three passes (`O(n)` time, `O(n)` space)
