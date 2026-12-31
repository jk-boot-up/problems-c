# 561. Array Partition — v1: Sort and take every other

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/array-partition/)

## Problem

Group `2n` integers into `n` pairs to maximize the sum of `min(a, b)` over all pairs. Return that sum.

**Example**
```
[1,4,3,2] → 4 ((1,2), (3,4)),   [6,2,6,5,1,2] → 9
```

**Constraints**
* `1 <= n <= 10^4`

## Approach: Sort and take every other

> Sort and pair neighbours; the sum of every other element (the smaller of each pair) is maximal.

**Pair neighbours after sorting.** The smallest element is a minimum anyway, so pair it with the next smallest to waste as little as possible;
repeat. The answer is the sum of elements at even indices of the sorted array.

* Time: **O(n log n)** — sorting.
* Space: **O(log n)** — the sort's stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/array_partition.h` | Interface, with who frees what |
| `src/array_partition.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_array_partition.c` | Tests |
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

* [v2-count-the-values](../v2-count-the-values/README.md): Count the values (`O(n + R)` time, `O(R)` space)
