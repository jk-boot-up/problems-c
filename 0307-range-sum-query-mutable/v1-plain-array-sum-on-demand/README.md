# 307. Range Sum Query - Mutable — v1: Plain array, sum on demand

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Fenwick Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/range-sum-query-mutable/)

## Problem

Implement `NumArray` supporting both updates and range sums:

* `NumArray(int[] nums)`
* `void update(int index, int val)` — set `nums[index] = val`.
* `int sumRange(int left, int right)` — the sum of `nums[left..right]`.

**Example**
```
nums = [1,3,5]
sumRange(0,2) → 9, update(1,2), sumRange(0,2) → 8
```

**Constraints**
* `1 <= nums.length <= 3 * 10^4`, up to `3 * 10^4` calls

## Approach: Plain array, sum on demand

> Updates are a single assignment; a range sum loops over the range.

**Direct.** Store the array. `update` assigns one cell; `sumRange` adds up `right - left + 1` cells.

* Time: **O(n)** — per query (updates are O(1)).
* Space: **O(n)** — the array copy.

## Project layout

| Path | Contents |
|------|----------|
| `src/num_array.h` | Interface, with who frees what |
| `src/num_array.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_num_array.c` | Tests |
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

* [v2-fenwick-binary-indexed-tree](../v2-fenwick-binary-indexed-tree/README.md): Fenwick (binary indexed) tree (`O(log n)` time, `O(n)` space)
