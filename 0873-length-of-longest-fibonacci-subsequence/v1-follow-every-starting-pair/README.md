# 873. Length of Longest Fibonacci Subsequence — v1: Follow every starting pair

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/length-of-longest-fibonacci-subsequence/)

## Problem

`arr` is strictly increasing. Return the length of the longest subsequence of at least three elements in which each element from the third on is the sum of the two before it, or 0.

**Example**
```
[1,2,3,4,5,6,7,8]   → 5   (1,2,3,5,8)
[1,3,7,11,12,14,18] → 3
```

**Constraints**
* `3 <= arr.length <= 1000`

## Approach: Follow every starting pair

> The first two elements determine the whole sequence; look up the next one in a set.

**Hash set.** The values at least double every two steps, so a sequence has at most about 43 elements up to `10^9`. Follow each pair until the next sum is missing.

* Time: **O(n² log V)** — `V` is the largest value.
* Space: **O(n)** — the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_fibonacci_subsequence.h` | Interface, with who frees what |
| `src/longest_fibonacci_subsequence.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_longest_fibonacci_subsequence.c` | Tests |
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

* [v2-dp-over-the-last-two-elements](../v2-dp-over-the-last-two-elements/README.md): DP over the last two elements (`O(n²)` time, `O(n²)` space)
