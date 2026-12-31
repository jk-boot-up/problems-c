# 3507. Minimum Pair Removal to Sort Array I — v2: Heap and linked neighbours

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-pair-removal-to-sort-array-i/)

## Problem

One operation takes the neighbouring pair with the smallest sum (the leftmost one on a tie) and replaces it by its sum. Return the number of operations until the array is non-decreasing.

**Example**
```
[5,2,3,1] → 2   ([5,2,4], then [5,6])
[1,2,2]   → 0
```

**Constraints**
* `1 <= n <= 50`, numbers from `-1000` to `1000`

## Approach: Heap and linked neighbours

> A heap finds the smallest pair; links to both neighbours make each merge cheap.

**Only local changes.** Count the places where a number is larger than the next one; the array is sorted when there are none. A merge changes only the pairs around it. Old heap entries are not removed: when an entry comes up whose left number is gone or whose sum is no longer right, skip it.

* Time: **O(n log n)** — each merge adds at most two heap entries.
* Space: **O(n)** — heap and links.

## Project layout

| Path | Contents |
|------|----------|
| `src/pair_removal.h` | Interface, with who frees what |
| `src/pair_removal.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `tests/test_pair_removal.c` | Tests |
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

* [v1-search-and-shift](../v1-search-and-shift/README.md): Search and shift (`O(n²)` time, `O(n)` space)
