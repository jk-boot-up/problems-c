# 2537. Count the Number of Good Subarrays — v2: Smallest window with k pairs

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-the-number-of-good-subarrays/)

## Problem

A subarray is good if it contains at least `k` pairs of equal elements at different indices. Return the number of good subarrays.

**Example**
```
[1,1,1,1,1], k = 10    → 1
[3,1,4,3,2,2,4], k = 2 → 4
```

**Constraints**
* `1 <= nums.length <= 10^5`

## Approach: Smallest window with k pairs

> If a window has enough pairs, every longer one that starts further left has them too.

**Count by the right end.** A new element `x` forms `count(x)` new pairs. While the window has at least `k` pairs, remove elements on the left. After that, all starts before `from` belong to good subarrays: add `from`.

* Time: **O(n)** — both ends move only forward.
* Space: **O(n)** — the counts.

## Project layout

| Path | Contents |
|------|----------|
| `src/good_subarrays_with_pairs.h` | Interface, with who frees what |
| `src/good_subarrays_with_pairs.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_good_subarrays_with_pairs.c` | Tests |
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

* [v1-extend-from-every-start](../v1-extend-from-every-start/README.md): Extend from every start (`O(n²)` time, `O(n)` space)
