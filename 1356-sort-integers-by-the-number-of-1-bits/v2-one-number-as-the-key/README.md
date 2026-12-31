# 1356. Sort Integers by The Number of 1 Bits — v2: One number as the key

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Sorting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sort-integers-by-the-number-of-1-bits/)

## Problem

Sort the numbers by the count of ones in their binary representation; for equal counts, by value.

**Example**
```
[0,1,2,3,4,5,6,7,8] → [0,1,2,4,8,3,5,6,7]
```

**Constraints**
* up to `500` numbers up to `10^4`

## Approach: One number as the key

> Put the number of bits in front of the value, so ordinary sorting does both comparisons.

**Combined key.** `bits · 100000 + value` is sorted first by the bits and then by the value, because each value is smaller than 100000. After sorting, `key % 100000` gives the value back. So the usual comparison of numbers is enough.

* Time: **O(n log n)** — sorting.
* Space: **O(1)** — the keys take the places of the values, besides the memory for sorting.

## Project layout

| Path | Contents |
|------|----------|
| `src/sort_by_bits.h` | Interface, with who frees what |
| `src/sort_by_bits.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_sort_by_bits.c` | Tests |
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

* [v1-insertion-sort-with-two-criteria](../v1-insertion-sort-with-two-criteria/README.md): Insertion sort with two criteria (`O(n²)` time, `O(1)` space)
