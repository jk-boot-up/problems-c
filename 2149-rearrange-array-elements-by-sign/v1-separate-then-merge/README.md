# 2149. Rearrange Array Elements by Sign — v1: Separate, then merge

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/rearrange-array-elements-by-sign/)

## Problem

`nums` has equally many positive and negative numbers. Return an array that starts with a positive number and alternates the signs, keeping the order within each sign.

**Example**
```
[3,1,-2,-5,2,-4] → [3,-2,1,-5,2,-4]
[-1,1]           → [1,-1]
```

**Constraints**
* `2 <= nums.length <= 2 * 10^5`

## Approach: Separate, then merge

> Collect both signs in lists and take from them in turn.

**Two lists.** Easy to extend when the numbers of positive and negative values differ: append the rest at the end.

* Time: **O(n)** — two passes.
* Space: **O(n)** — lists and result.

## Project layout

| Path | Contents |
|------|----------|
| `src/rearrange_by_sign.h` | Interface, with who frees what |
| `src/rearrange_by_sign.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_rearrange_by_sign.c` | Tests |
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

* [v2-two-write-positions](../v2-two-write-positions/README.md): Two write positions (`O(n)` time, `O(n)` space)
