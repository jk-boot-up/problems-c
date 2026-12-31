# 3356. Zero Array Transformation II — v1: Binary search over k

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/zero-array-transformation-ii/)

## Problem

Query `[l, r, v]` allows each number in `l … r` to be reduced by at most `v`, chosen separately per index. Return the smallest `k` for which the first `k` queries can make all numbers 0, or `-1`.

**Example**
```
[2,0,2], [[0,2,1],[0,2,1],[1,1,3]] → 2
[4,3,2,1], [[1,3,2],[0,2,1]]       → -1
```

**Constraints**
* up to `10^5` numbers and queries

## Approach: Binary search over k

> More queries never hurt, so search the smallest k that is sufficient.

**Test with a difference array.** For a fixed `k`, add the first `k` ranges to a difference array and compare its running sum with each number.

* Time: **O((n + q) log q)** — one test per search step.
* Space: **O(n)** — the difference array.

## Project layout

| Path | Contents |
|------|----------|
| `src/zero_array_two.h` | Interface, with who frees what |
| `src/zero_array_two.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_zero_array_two.c` | Tests |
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

* [v2-use-queries-only-on-demand](../v2-use-queries-only-on-demand/README.md): Use queries only on demand (`O(n + q)` time, `O(n)` space)
