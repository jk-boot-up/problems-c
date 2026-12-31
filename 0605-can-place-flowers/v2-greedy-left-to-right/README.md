# 605. Can Place Flowers — v2: Greedy left to right

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/can-place-flowers/)

## Problem

A flowerbed is an array of `0` (empty) and `1` (planted); flowers may not be adjacent. Return `true` if `n` new flowers can be planted.

**Example**
```
flowerbed = [1,0,0,0,1], n = 1 → true
flowerbed = [1,0,0,0,1], n = 2 → false
```

**Constraints**
* `1 <= flowerbed.length <= 2 * 10^4`

## Approach: Greedy left to right

> Plant greedily in every empty plot whose neighbours are empty too.

**Greedy.** Scan left to right; plant in plot `i` when it and both neighbours (treating the ends as empty) are `0`. Planting as early as
possible never blocks a better arrangement.

* Time: **O(n)** — one pass.
* Space: **O(1)** — works on a copy only to avoid changing the input.

## Project layout

| Path | Contents |
|------|----------|
| `src/can_place_flowers.h` | Interface, with who frees what |
| `src/can_place_flowers.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_can_place_flowers.c` | Tests |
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

* [v1-count-the-gaps](../v1-count-the-gaps/README.md): Count the gaps (`O(n)` time, `O(1)` space)
