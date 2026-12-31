# 2657. Find the Prefix Common Array of Two Arrays — v2: Count numbers seen twice

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Counting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-prefix-common-array-of-two-arrays/)

## Problem

`A` and `B` are permutations of `1 … n`. Return the array `C` in which `C[i]` is the number of values that occur in both `A[0..i]` and `B[0..i]`.

**Example**
```
A = [1,3,2,4], B = [3,1,2,4] → [0,2,3,4]
A = [2,3,1], B = [3,1,2]     → [0,1,3]
```

**Constraints**
* `1 <= n <= 50`

## Approach: Count numbers seen twice

> A number is common as soon as it has been seen for the second time.

**One marker array.** Every value occurs exactly once in each array. Mark `A[i]` and `B[i]`; if a value is already marked, its other copy came before, so the number of common values grows by 1.

* Time: **O(n)** — two values per index.
* Space: **O(n)** — the markers.

## Project layout

| Path | Contents |
|------|----------|
| `src/prefix_common_array.h` | Interface, with who frees what |
| `src/prefix_common_array.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_prefix_common_array.c` | Tests |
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

* [v1-intersect-bit-sets](../v1-intersect-bit-sets/README.md): Intersect bit sets (`O(n)` time, `O(1)` space)
