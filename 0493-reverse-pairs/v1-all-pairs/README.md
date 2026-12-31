# 493. Reverse Pairs — v1: All pairs

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Divide & Conquer &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reverse-pairs/)

## Problem

Return the number of pairs `i < j` with `nums[i] > 2 * nums[j]`.

**Example**
```
[1,3,2,3,1] → 2
[2,4,3,5,1] → 3
```

**Constraints**
* `1 <= nums.length <= 5 * 10^4`, values fit in `int`

## Approach: All pairs

> Test the condition for every pair.

**Brute force.** Two nested loops over `i < j`, with `long long` arithmetic.

* Time: **O(n²)** — all pairs.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/reverse_pairs.h` | Interface, with who frees what |
| `src/reverse_pairs.c` | Solution |
| `tests/test_reverse_pairs.c` | Tests |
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

* [v2-fenwick-tree-over-sorted-values](../v2-fenwick-tree-over-sorted-values/README.md): Fenwick tree over sorted values (`O(n log n)` time, `O(n)` space)
* [v3-merge-sort-with-counting](../v3-merge-sort-with-counting/README.md): Merge sort with counting (`O(n log n)` time, `O(n)` space)
