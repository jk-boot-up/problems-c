# 560. Subarray Sum Equals K — v2: Prefix sums + hash map

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/subarray-sum-equals-k/)

## Problem

Return the number of contiguous subarrays of `nums` whose sum equals `k`.

**Example**
```
nums = [1,1,1], k = 2 → 2,   nums = [1,2,3], k = 3 → 2
```

**Constraints**
* `1 <= nums.length <= 2 * 10^4`; `-1000 <= nums[i] <= 1000`

## Approach: Prefix sums + hash map

> A subarray sums to k when two prefix sums differ by k; count earlier prefix sums in a hash map.

**Prefix-sum counting.** Let `sum` be the running total. A subarray ending here sums to `k` when an earlier prefix equals `sum - k`. Keep
how many times each prefix sum occurred in a `HashMap` (starting with `0 → 1`). Negative numbers make a sliding window impossible.

* Time: **O(n)** — one pass with O(1) map operations.
* Space: **O(n)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/subarray_sum_equals_k.h` | Interface, with who frees what |
| `src/subarray_sum_equals_k.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_subarray_sum_equals_k.c` | Tests |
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

* [v1-extend-every-start](../v1-extend-every-start/README.md): Extend every start (`O(n²)` time, `O(1)` space)
