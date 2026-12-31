# 2461. Maximum Sum of Distinct Subarrays With Length K — v2: Window that shrinks at duplicates

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-sum-of-distinct-subarrays-with-length-k/)

## Problem

Return the largest sum of a subarray of length `k` whose elements are all different, or 0.

**Example**
```
[1,5,4,2,9,9,9], k = 3 → 15
[4,4,4], k = 3         → 0
```

**Constraints**
* `1 <= k <= nums.length <= 10^5`

## Approach: Window that shrinks at duplicates

> Remember the last position of each value; the window must begin after a duplicate and be at most k long.

**Moving start.** For each new element, the start must be behind its previous occurrence and at least `i - k + 1`. Subtract the elements that leave. If the window has exactly `k` elements, its sum is a candidate.

* Time: **O(n)** — each element enters and leaves once.
* Space: **O(n)** — the last positions.

## Project layout

| Path | Contents |
|------|----------|
| `src/distinct_window_sum.h` | Interface, with who frees what |
| `src/distinct_window_sum.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_distinct_window_sum.c` | Tests |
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

* [v1-check-every-window](../v1-check-every-window/README.md): Check every window (`O(n · k)` time, `O(k)` space)
