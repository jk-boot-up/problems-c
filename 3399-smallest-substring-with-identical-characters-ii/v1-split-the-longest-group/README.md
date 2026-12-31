# 3399. Smallest Substring With Identical Characters II — v1: Split the longest group

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/smallest-substring-with-identical-characters-ii/)

## Problem

Flip at most `numOps` characters of the binary string `s`. Return the smallest possible length of the longest group of equal characters.

**Example**
```
"000001", numOps = 1 → 2
"0000", numOps = 2   → 1
"0101", numOps = 0   → 1
```

**Constraints**
* `1 <= n <= 10^5`

## Approach: Split the longest group

> Use each flip where the longest piece currently is.

**Heap.** With `f` flips, a group of `g` falls into `f + 1` pieces whose longest has `g / (f + 1)` characters. Always give the next flip to the group with the longest piece. If length 1 is impossible for the whole string, the result is at least 2.

* Time: **O(n + k log n)** — one heap operation for each of the `k` flips.
* Space: **O(n)** — the groups.

## Project layout

| Path | Contents |
|------|----------|
| `src/shortest_identical_run.h` | Interface, with who frees what |
| `src/shortest_identical_run.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_shortest_identical_run.c` | Tests |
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

* [v2-search-the-allowed-length](../v2-search-the-allowed-length/README.md): Search the allowed length (`O(n log n)` time, `O(1)` space)
