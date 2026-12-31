# 2542. Maximum Subsequence Score — v2: Sort by nums2 + min-heap of nums1

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-subsequence-score/)

## Problem

Choose `k` indices. The score is `(sum of chosen nums1) × (minimum of chosen nums2)`. Return the maximum score.

**Example**
```
nums1 = [1,3,3,2], nums2 = [2,1,3,4], k = 3 → 12
nums1 = [4,2,3,1,1], nums2 = [7,5,10,9,6], k = 1 → 30
```

**Constraints**
* `1 <= k <= n <= 10^5`

## Approach: Sort by nums2 + min-heap of nums1

> Fix the minimum of nums2 by sorting it in descending order; keep the k largest nums1 values seen so far in a min-heap.

**Enumerate the minimum.** Sort index pairs by `nums2` descending. When we reach pair `i`, its `nums2` is the smallest so far, so it can be
the minimum; pair it with the `k - 1` largest `nums1` values from earlier pairs, maintained in a min-heap with a running sum (in a `long long`).

* Time: **O(n log n)** — sorting plus heap operations.
* Space: **O(n)** — the sorted indices and the heap.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_subsequence_score.h` | Interface, with who frees what |
| `src/maximum_subsequence_score.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_subsequence_score.c` | Tests |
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

* [v1-try-all-selections](../v1-try-all-selections/README.md): Try all selections (`O(2ⁿ)` time, `O(n)` space)
