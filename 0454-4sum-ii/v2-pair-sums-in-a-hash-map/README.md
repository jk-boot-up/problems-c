# 454. 4Sum II — v2: Pair sums in a hash map

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/4sum-ii/)

## Problem

Given four arrays of length `n`, count tuples `(i, j, k, l)` with `nums1[i] + nums2[j] + nums3[k] + nums4[l] == 0`.

**Example**
```
nums1 = [1,2], nums2 = [-2,-1], nums3 = [-1,2], nums4 = [0,2] → 2
nums1 = [0], nums2 = [0], nums3 = [0], nums4 = [0] → 1
```

**Constraints**
* `1 <= n <= 200`, `-2^28 <= values <= 2^28`

## Approach: Pair sums in a hash map

> Meet in the middle: count every a + b, then look up −(c + d).

**Split in halves.** Store how often each sum `a + b` occurs (from the first two arrays) in a `HashMap`. For each `c + d` from the other
two, add the count of `-(c + d)`.

* Time: **O(n²)** — two double loops.
* Space: **O(n²)** — up to `n²` distinct sums.

## Project layout

| Path | Contents |
|------|----------|
| `src/four_sum_ii.h` | Interface, with who frees what |
| `src/four_sum_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_four_sum_ii.c` | Tests |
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

* [v1-try-every-tuple](../v1-try-every-tuple/README.md): Try every tuple (`O(n⁴)` time, `O(1)` space)
