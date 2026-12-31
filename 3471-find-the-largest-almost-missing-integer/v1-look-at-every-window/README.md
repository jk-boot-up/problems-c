# 3471. Find the Largest Almost Missing Integer — v1: Look at every window

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Counting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-largest-almost-missing-integer/)

## Problem

A number is almost missing if it occurs in exactly one subarray of length `k`. Return the largest almost missing number, or `-1`.

**Example**
```
[3,9,2,1,7], k = 3   → 7
[3,9,7,2,1,7], k = 4 → 3
[0,0], k = 1         → -1
```

**Constraints**
* `1 <= k <= n <= 50`, values from `0` to `50`

## Approach: Look at every window

> Count for each value in how many windows it occurs.

**Definition as code.** For each value, go through the array and note in how many windows it lies: windows that contain it more than once count only once.

* Time: **O(n · k)** — all windows with all their numbers.
* Space: **O(1)** — two arrays with 51 entries.

## Project layout

| Path | Contents |
|------|----------|
| `src/almost_missing.h` | Interface, with who frees what |
| `src/almost_missing.c` | Solution |
| `tests/test_almost_missing.c` | Tests |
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

* [v2-only-the-ends-matter](../v2-only-the-ends-matter/README.md): Only the ends matter (`O(n)` time, `O(1)` space)
