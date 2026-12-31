# 540. Single Element in a Sorted Array — v1: XOR everything

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/single-element-in-a-sorted-array/)

## Problem

In the sorted array `nums` every value appears exactly twice except one, which appears once. Find it in O(log n) time and O(1) space.

**Example**
```
[1,1,2,3,3,4,4,8,8]   → 2
[3,3,7,7,10,11,11]    → 10
```

**Constraints**
* `1 <= nums.length <= 10^5`

## Approach: XOR everything

> Equal numbers cancel under XOR, so only the single one remains.

**Cancel the pairs.** `x ^ x = 0` and `x ^ 0 = x`. XOR of the whole array leaves the unpaired value. It ignores that the array is sorted.

* Time: **O(n)** — reads every number.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/single_element_sorted.h` | Interface, with who frees what |
| `src/single_element_sorted.c` | Solution |
| `tests/test_single_element_sorted.c` | Tests |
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

* [v2-binary-search-on-pairs](../v2-binary-search-on-pairs/README.md): Binary search on pairs (`O(log n)` time, `O(1)` space)
