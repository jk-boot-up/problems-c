# 3010. Divide an Array Into Subarrays With Minimum Cost I — v1: Try all divisions

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/divide-an-array-into-subarrays-with-minimum-cost-i/)

## Problem

Divide `nums` into three consecutive non-empty parts. The cost of a part is its first element. Return the smallest total cost.

**Example**
```
[1,2,3,12] → 6
[5,4,3]    → 12
[10,3,1,1] → 12
```

**Constraints**
* `3 <= n <= 50`, `1 <= nums[i] <= 50`

## Approach: Try all divisions

> Choose the start of the second and third part with two loops.

**Brute force.** Fast enough for 50 elements.

* Time: **O(n²)** — all pairs of starts.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/three_parts_minimum_cost.h` | Interface, with who frees what |
| `src/three_parts_minimum_cost.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_three_parts_minimum_cost.c` | Tests |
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

* [v2-two-smallest-after-the-first](../v2-two-smallest-after-the-first/README.md): Two smallest after the first (`O(n)` time, `O(1)` space)
