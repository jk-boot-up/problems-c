# 2958. Length of Longest Subarray With at Most K Frequency — v2: Shrink until the count fits

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/length-of-longest-subarray-with-at-most-k-frequency/)

## Problem

A subarray is good if no number occurs in it more than `k` times. Return the length of the longest good subarray.

**Example**
```
[1,2,3,1,2,3,1,2], k = 2 → 6
[1,2,1,2,1,2,1,2], k = 1 → 2
[5,5,5,5,5,5,5], k = 4   → 4
```

**Constraints**
* up to `10^5` numbers up to `10^9`

## Approach: Shrink until the count fits

> Only the number that was just added can occur too often.

**Window with counters.** Add the number at the right end. If its count is now `k + 1`, remove numbers at the left until one copy of it has left the window. Then the window is good again.

* Time: **O(n)** — each number enters and leaves at most once.
* Space: **O(n)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/at_most_k_frequency.h` | Interface, with who frees what |
| `src/at_most_k_frequency.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_at_most_k_frequency.c` | Tests |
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

* [v1-extend-from-each-start](../v1-extend-from-each-start/README.md): Extend from each start (`O(n²)` time, `O(n)` space)
