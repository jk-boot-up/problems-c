# 2866. Beautiful Towers II — v2: Best slope from both sides

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Monotonic Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/beautiful-towers-ii/)

## Problem

Build `n` towers with heights between 1 and `maxHeights[i]`. They must form a mountain: never falling up to a peak, never rising after it. Return the largest possible sum of heights.

**Example**
```
[5,3,4,1,1]   → 13   (5,3,3,1,1)
[6,5,3,9,2,7] → 22   (3,3,3,9,2,2)
[3,2,5,5,2,3] → 18   (2,2,5,5,2,2)
```

**Constraints**
* up to `10^5` towers, heights up to `10^9`

## Approach: Best slope from both sides

> Compute the best rising part for every peak from the left and from the right.

**Monotonic stack.** With the peak at `i`, all towers to the left up to the last lower one have height `h[i]`; from there on, the best slope of that lower tower is already known. The stack finds the last lower tower. Do the same from the right and add both, minus the peak that is counted twice.

* Time: **O(n)** — every index is pushed and popped once per direction.
* Space: **O(n)** — stack and sums.

## Project layout

| Path | Contents |
|------|----------|
| `src/beautiful_towers.h` | Interface, with who frees what |
| `src/beautiful_towers.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_beautiful_towers.c` | Tests |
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

* [v1-try-every-peak](../v1-try-every-peak/README.md): Try every peak (`O(n²)` time, `O(1)` space)
