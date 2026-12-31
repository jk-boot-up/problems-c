# 532. K-diff Pairs in an Array — v2: Look up the partner

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/k-diff-pairs-in-an-array/)

## Problem

Return how many different pairs of values `(a, b)` with `|a - b| = k` can be formed from two different positions.

**Example**
```
[3,1,4,1,5], k = 2 → 2   ((1,3), (3,5))
[1,2,3,4,5], k = 1 → 4
[1,3,1,5,4], k = 0 → 1   ((1,1))
```

**Constraints**
* `1 <= nums.length <= 10^4`, `0 <= k <= 10^7`

## Approach: Look up the partner

> Go through the different values once and look for value + k.

**Count, then ask.** The map holds each value once, so every pair is found once, from its smaller value. For `k = 0`, a value needs to occur at least twice.

* Time: **O(n)** — one pass for counting, one over the values.
* Space: **O(n)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/k_diff_pairs.h` | Interface, with who frees what |
| `src/k_diff_pairs.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_k_diff_pairs.c` | Tests |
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

* [v1-sort-and-two-pointers](../v1-sort-and-two-pointers/README.md): Sort and two pointers (`O(n log n)` time, `O(n)` space)
