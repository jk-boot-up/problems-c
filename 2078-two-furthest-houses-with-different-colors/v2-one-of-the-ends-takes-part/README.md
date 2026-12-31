# 2078. Two Furthest Houses With Different Colors — v2: One of the ends takes part

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/two-furthest-houses-with-different-colors/)

## Problem

`colors[i]` is the color of house `i`. Return the greatest distance between two houses with different colors.

**Example**
```
[1,1,1,6,1,1,1] → 3
[1,8,3,8,3]     → 4
[0,1]           → 1
```

**Constraints**
* `2 <= n <= 100`; at least two colors occur

## Approach: One of the ends takes part

> The widest pair always contains the first or the last house.

**Why the ends suffice.** If both ends differ, they are the answer. If they have the same color, any house with another color differs from both, and the farther end gives a larger distance than any inner partner. So compare every house with the first and the last one.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/furthest_houses.h` | Interface, with who frees what |
| `src/furthest_houses.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_furthest_houses.c` | Tests |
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

* [v1-compare-all-pairs](../v1-compare-all-pairs/README.md): Compare all pairs (`O(n²)` time, `O(1)` space)
