# 347. Top K Frequent Elements — v2: Counting + bucket sort

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/top-k-frequent-elements/)

## Problem

Return the `k` most frequent elements of `nums`, in any order. The answer is guaranteed to be unique.

**Example**
```
nums = [1,1,1,2,2,3], k = 2 → [1,2]
nums = [1], k = 1            → [1]
```

**Constraints**
* `1 <= nums.length <= 10^5`; `1 <= k <=` number of distinct values

**Follow-up:** better than O(n log n).

## Approach: Counting + bucket sort

> Count with a hash map, then drop each value into a bucket indexed by its count and read buckets from the top.

**Bucket sort by frequency.** Count each value in a `HashMap`. A count is at most `n`, so put each value into `bucket[count]`.
Walk the buckets from `n` down to 1, collecting values until `k` are found.

* Time: **O(n)** — counting and bucketing are linear.
* Space: **O(n)** — the map and the buckets.

## Project layout

| Path | Contents |
|------|----------|
| `src/top_k_frequent.h` | Interface, with who frees what |
| `src/top_k_frequent.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_top_k_frequent.c` | Tests |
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

* [v1-counting-min-heap-of-size-k](../v1-counting-min-heap-of-size-k/README.md): Counting + min-heap of size k (`O(n log k)` time, `O(n)` space)
