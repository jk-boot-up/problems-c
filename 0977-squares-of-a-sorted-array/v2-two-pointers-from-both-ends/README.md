# 977. Squares of a Sorted Array — v2: Two pointers from both ends

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/squares-of-a-sorted-array/)

## Problem

Given a sorted array (which may contain negatives), return the squares of its values in sorted order, in O(n).

**Example**
```
[-4,-1,0,3,10] → [0,1,9,16,100],   [-7,-3,2,3,11] → [4,9,9,49,121]
```

**Constraints**
* `1 <= nums.length <= 10^4`

## Approach: Two pointers from both ends

> The largest square is at one of the two ends; fill the result from the back with two pointers.

**Ends hold the extremes.** Compare `|nums[l]|` and `|nums[r]|`; write the larger square at the back of the output and move that pointer.

* Time: **O(n)** — one pass.
* Space: **O(1)** — apart from the output.

## Project layout

| Path | Contents |
|------|----------|
| `src/squares_of_sorted_array.h` | Interface, with who frees what |
| `src/squares_of_sorted_array.c` | Solution |
| `tests/test_squares_of_sorted_array.c` | Tests |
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

* [v1-square-and-sort](../v1-square-and-sort/README.md): Square and sort (`O(n log n)` time, `O(log n)` space)
