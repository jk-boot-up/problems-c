# 845. Longest Mountain in Array — v1: Lengths of both slopes

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/longest-mountain-in-array/)

## Problem

A mountain has at least 3 elements, rises strictly to a peak and then falls strictly. Return the length of the longest contiguous mountain in `arr`, or 0.

**Example**
```
[2,1,4,7,3,2,5] → 5   (1,4,7,3,2)
[2,2,2]         → 0
```

**Constraints**
* `1 <= arr.length <= 10^4`

## Approach: Lengths of both slopes

> Compute for each element how long it rises before and falls after it.

**Two passes.** `up[i]` counts rising steps ending at `i`, `down[i]` falling steps starting there. A peak needs both to be positive; its mountain has `up + down + 1` elements.

* Time: **O(n)** — three passes.
* Space: **O(n)** — two arrays.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_mountain.h` | Interface, with who frees what |
| `src/longest_mountain.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_longest_mountain.c` | Tests |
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

* [v2-climb-and-descend](../v2-climb-and-descend/README.md): Climb and descend (`O(n)` time, `O(1)` space)
