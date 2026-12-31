# 3191. Minimum Operations to Make Binary Array Elements Equal to One I — v2: Carry the active flips

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-operations-to-make-binary-array-elements-equal-to-one-i/)

## Problem

One operation flips three consecutive elements of a binary array. Return the fewest operations that make all elements 1, or -1.

**Example**
```
[0,1,1,1,0,0] → 3
[0,1,1,1]     → -1
```

**Constraints**
* `3 <= nums.length <= 10^5`

## Approach: Carry the active flips

> From left to right there is no choice: a 0 must be flipped by the group that starts there.

**Greedy without changing the array.** The first element can only be changed by the first group, and so on. Whether index `i` is flipped by earlier groups depends only on the two groups starting at `i - 1` and `i - 2`. Keep these as two bits. If the current value is 0, a new group starts here, which must still fit into the array.

* Time: **O(n)** — one pass.
* Space: **O(1)** — two bits.

## Project layout

| Path | Contents |
|------|----------|
| `src/flip_three_to_ones.h` | Interface, with who frees what |
| `src/flip_three_to_ones.c` | Solution |
| `tests/test_flip_three_to_ones.c` | Tests |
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

* [v1-flip-in-a-copy](../v1-flip-in-a-copy/README.md): Flip in a copy (`O(n)` time, `O(n)` space)
