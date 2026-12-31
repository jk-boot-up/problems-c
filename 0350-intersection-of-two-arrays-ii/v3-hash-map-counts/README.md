# 350. Intersection of Two Arrays II — v3: Hash map counts

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/intersection-of-two-arrays-ii/)

## Problem

Return the intersection of `nums1` and `nums2`, where each value appears as many times as it shows in **both** arrays, in any order.

**Example**
```
[1,2,2,1], [2,2] → [2,2],   [4,9,5], [9,4,9,8,4] → [4,9]
```

**Constraints**
* `1 <= length <= 1000`

## Approach: Hash map counts

> Count nums1 in a hash map; each value of nums2 that still has a count left is matched once.

**Counting.** Count `nums1` in a `HashMap`. For each value of `nums2` with a positive count, output it and decrement the count.

* Time: **O(m + n)** — linear map operations.
* Space: **O(m)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/intersection_of_two_arrays_ii.h` | Interface, with who frees what |
| `src/intersection_of_two_arrays_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_intersection_of_two_arrays_ii.c` | Tests |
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

* [v1-strike-out-matches](../v1-strike-out-matches/README.md): Strike out matches (`O(m · n)` time, `O(n)` space)
* [v2-sort-and-walk-together](../v2-sort-and-walk-together/README.md): Sort and walk together (`O(m log m + n log n)` time, `O(m + n)` space)
