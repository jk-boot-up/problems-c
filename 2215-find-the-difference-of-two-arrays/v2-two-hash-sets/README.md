# 2215. Find the Difference of Two Arrays — v2: Two hash sets

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-difference-of-two-arrays/)

## Problem

Return `[a, b]` where `a` holds the distinct values of `nums1` not in `nums2`, and `b` the distinct values of `nums2` not in `nums1`
(any order).

**Example**
```
nums1 = [1,2,3], nums2 = [2,4,6] → [[1,3],[4,6]]
```

**Constraints**
* `1 <= nums1.length, nums2.length <= 1000`

## Approach: Two hash sets

> Put each array in a hash set; keep the distinct values missing from the other set.

**Sets.** Build `HashMap`s of both arrays, then collect each set's values that the other lacks.

* Time: **O(m + n)** — linear set operations.
* Space: **O(m + n)** — the sets.

## Project layout

| Path | Contents |
|------|----------|
| `src/difference_of_two_arrays.h` | Interface, with who frees what |
| `src/difference_of_two_arrays.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_difference_of_two_arrays.c` | Tests |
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

* [v1-search-in-the-other-array](../v1-search-in-the-other-array/README.md): Search in the other array (`O(m · n + m² + n²)` time, `O(m + n)` space)
