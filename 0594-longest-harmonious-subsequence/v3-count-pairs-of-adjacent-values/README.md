# 594. Longest Harmonious Subsequence — v3: Count pairs of adjacent values

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/longest-harmonious-subsequence/)

## Problem

A **harmonious** array has a difference of exactly 1 between its maximum and minimum. Return the length of the longest harmonious
subsequence of `nums`.

**Example**
```
[1,3,2,2,5,2,3,7] → 5 ([3,2,2,2,3]),   [1,2,3,4] → 2,   [1,1,1,1] → 0
```

**Constraints**
* `1 <= nums.length <= 2 * 10^4`

## Approach: Count pairs of adjacent values

> A harmonious subsequence uses only two values x and x + 1; count values and try every x.

**Counting.** Count each value in a `HashMap`. For each value `x` that also has `x + 1`, the subsequence of all `x` and `x + 1` has length
`count[x] + count[x+1]`.

* Time: **O(n)** — counting and one pass over the keys.
* Space: **O(n)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_harmonious_subsequence.h` | Interface, with who frees what |
| `src/longest_harmonious_subsequence.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_longest_harmonious_subsequence.c` | Tests |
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

* [v1-try-each-number-as-the-smaller-one](../v1-try-each-number-as-the-smaller-one/README.md): Try each number as the smaller one (`O(n²)` time, `O(1)` space)
* [v2-sort-and-slide-a-window](../v2-sort-and-slide-a-window/README.md): Sort and slide a window (`O(n log n)` time, `O(1)` space)
