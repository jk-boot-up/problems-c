# 2441. Largest Positive Integer That Exists With Its Negative — v3: Set of seen numbers

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/largest-positive-integer-that-exists-with-its-negative/)

## Problem

Return the largest positive `k` for which both `k` and `-k` are in `nums`, or `-1`. There is no 0 in the array.

**Example**
```
[-1,2,-3,3]      → 3
[-1,10,6,7,-7,1] → 7
[-10,8,6,7,-2,-3] → -1
```

**Constraints**
* up to `1000` numbers from `-1000` to `1000`

## Approach: Set of seen numbers

> When a number arrives, check whether its opposite was already seen.

**One pass.** The later one of the two finds the earlier one in the set. The answer is the largest absolute value among all hits.

* Time: **O(n)** — one lookup per number.
* Space: **O(n)** — the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/largest_with_negative.h` | Interface, with who frees what |
| `src/largest_with_negative.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_largest_with_negative.c` | Tests |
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
* [v2-sort-and-close-in](../v2-sort-and-close-in/README.md): Sort and close in (`O(n log n)` time, `O(n)` space)
