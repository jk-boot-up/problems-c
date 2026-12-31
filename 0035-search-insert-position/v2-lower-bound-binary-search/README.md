# 35. Search Insert Position — v2: Lower-bound binary search

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/search-insert-position/)

## Problem

Given a sorted array of **distinct** integers and a `target`, return the index of `target` if present, otherwise the index where it
would be inserted to keep the order. Run in O(log n).

**Example**
```
nums = [1,3,5,6]:  target 5 → 2,  target 2 → 1,  target 7 → 4
```

**Constraints**
* `1 <= nums.length <= 10^4`; sorted and distinct.

## Approach: Lower-bound binary search

> Binary search for the first index whose value is at least the target.

**Lower bound.** Search `[lo, hi)` with `hi = n`. If `nums[mid] < target`, the answer is right of `mid`; otherwise it is `mid` or
to its left. When `lo == hi`, that is the first index with `nums[i] >= target`.

* Time: **O(log n)** — the range halves each step.
* Space: **O(1)** — two indices.

## Project layout

| Path | Contents |
|------|----------|
| `src/search_insert_position.h` | Interface, with who frees what |
| `src/search_insert_position.c` | Solution |
| `tests/test_search_insert_position.c` | Tests |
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

* [v1-linear-search](../v1-linear-search/README.md): Linear search (`O(n)` time, `O(1)` space)
