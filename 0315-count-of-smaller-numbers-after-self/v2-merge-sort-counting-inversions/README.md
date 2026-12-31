# 315. Count of Smaller Numbers After Self — v2: Merge sort counting inversions

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Divide and Conquer &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-of-smaller-numbers-after-self/)

## Problem

For each `nums[i]`, count how many elements to its **right** are strictly smaller. Return the counts.

**Example**
```
[5,2,6,1] → [2,1,1,0]
[-1]      → [0]
[-1,-1]   → [0,0]
```

**Constraints**
* `1 <= nums.length <= 10^5`, `-10^4 <= nums[i] <= 10^4`

## Approach: Merge sort counting inversions

> During merge sort, every right-half element that is placed before a left-half element is smaller and lies after it.

**Merge sort on indices.** Sort an index array by value. When merging two sorted halves, an element taken from the left half has
exactly `j - (mid + 1)` right-half elements already placed before it, and those are smaller (ties go left first, so only strictly
smaller ones count) and originally to its right. Add that to its count.

* Time: **O(n log n)** — merge sort.
* Space: **O(n)** — the index and buffer arrays.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_smaller.h` | Interface, with who frees what |
| `src/count_smaller.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_count_smaller.c` | Tests |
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

* [v1-brute-force](../v1-brute-force/README.md): Brute force (`O(n²)` time, `O(1)` space)
