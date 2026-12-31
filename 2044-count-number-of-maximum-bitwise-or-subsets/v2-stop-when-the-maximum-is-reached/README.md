# 2044. Count Number of Maximum Bitwise-OR Subsets — v2: Stop when the maximum is reached

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-number-of-maximum-bitwise-or-subsets/)

## Problem

The largest possible OR of a subset is the OR of all numbers. Return how many non-empty subsets reach it; subsets with different indices are different.

**Example**
```
[3,1]     → 2
[2,2,2]   → 7
[3,2,1,5] → 6
```

**Constraints**
* `1 <= nums.length <= 16`

## Approach: Stop when the maximum is reached

> As soon as a subset has the maximum OR, all ways to continue it count at once.

**Take or leave, with a shortcut.** Decide for each number whether it belongs to the subset. OR never loses bits, so once the maximum is reached, the remaining `r` numbers can be chosen freely: `2^r` subsets.

* Time: **O(2^n)** — in the worst case; the shortcut often saves most of it.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_or_subsets.h` | Interface, with who frees what |
| `src/maximum_or_subsets.c` | Solution |
| `tests/test_maximum_or_subsets.c` | Tests |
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

* [v1-all-subsets-as-bitmasks](../v1-all-subsets-as-bitmasks/README.md): All subsets as bitmasks (`O(2^n)` time, `O(2^n)` space)
