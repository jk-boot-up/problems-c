# 2336. Smallest Number in Infinite Set — v2: Counter + min-heap of returned numbers

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/smallest-number-in-infinite-set/)

## Problem

The set initially contains every positive integer. Implement:
* `popSmallest()`: remove and return the smallest number;
* `addBack(num)`: put `num` back if it is not already in the set.

**Example**
```
addBack(2); popSmallest() → 1; popSmallest() → 2; popSmallest() → 3;
addBack(1); popSmallest() → 1; popSmallest() → 4; popSmallest() → 5
```

**Constraints**
* `1 <= num <= 1000`; at most 1000 calls.

## Approach: Counter + min-heap of returned numbers

> Numbers from 'next' upward are implicitly present; returned numbers below 'next' live in a min-heap (with a set to avoid duplicates).

**Two parts.** `next` is the smallest number never popped; everything from `next` upward is present. Numbers added back below `next` go into a
min-heap, with a `HashMap` to prevent duplicates. `popSmallest` takes from the heap if it is not empty, otherwise returns `next++`.

* Time: **O(log n)** — per operation.
* Space: **O(n)** — the heap and set.

## Project layout

| Path | Contents |
|------|----------|
| `src/smallest_infinite_set.h` | Interface, with who frees what |
| `src/smallest_infinite_set.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/heap.h` | Binary heap written from scratch |
| `tests/test_smallest_infinite_set.c` | Tests |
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

* [v1-set-of-removed-numbers](../v1-set-of-removed-numbers/README.md): Set of removed numbers (`O(n)` time, `O(n)` space)
