# 754. Reach a Number — v2: Parity of the overshoot

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reach-a-number/)

## Problem

You start at 0. Move number `i` goes `i` steps to the left or to the right. Return the fewest moves to land exactly on `target`.

**Example**
```
2 → 3   (1 − 2 + 3)
3 → 2   (1 + 2)
```

**Constraints**
* `-10^9 <= target <= 10^9`, `target != 0`

## Approach: Parity of the overshoot

> Go right until the target is reached or passed by an even distance; then flipping one move fixes it.

**Flipping changes the sum by an even number.** By symmetry use `|target|`. Turning move `i` around lowers the sum by `2i`. So `k` moves work exactly if `1 + … + k >= target` and the difference is even. A formula gives the smallest `k` that is large enough; at most two more moves repair the parity.

* Time: **O(1)** — a square root and at most two steps.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/reach_number.h` | Interface, with who frees what |
| `src/reach_number.c` | Solution |
| `tests/test_reach_number.c` | Tests |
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

* [v1-add-moves-one-by-one](../v1-add-moves-one-by-one/README.md): Add moves one by one (`O(√t)` time, `O(1)` space)
