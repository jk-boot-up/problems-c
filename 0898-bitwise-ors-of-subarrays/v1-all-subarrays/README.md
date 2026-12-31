# 898. Bitwise ORs of Subarrays — v1: All subarrays

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/bitwise-ors-of-subarrays/)

## Problem

Return the number of different values of the bitwise OR over all non-empty subarrays of `arr`.

**Example**
```
[0]     → 1
[1,1,2] → 3   (1, 2, 3)
[1,2,4] → 6
```

**Constraints**
* `1 <= arr.length <= 5 * 10^4`, `0 <= arr[i] <= 10^9`

## Approach: All subarrays

> Extend every start and put each OR value into a set.

**Brute force.** The OR of a longer subarray is the previous one OR the new element.

* Time: **O(n²)** — all subarrays.
* Space: **O(n · 31)** — the different values.

## Project layout

| Path | Contents |
|------|----------|
| `src/subarray_bitwise_ors.h` | Interface, with who frees what |
| `src/subarray_bitwise_ors.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_subarray_bitwise_ors.c` | Tests |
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

* [v2-values-ending-here](../v2-values-ending-here/README.md): Values ending here (`O(n · 31)` time, `O(n · 31)` space)
