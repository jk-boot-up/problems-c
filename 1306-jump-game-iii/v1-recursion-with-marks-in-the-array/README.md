# 1306. Jump Game III — v1: Recursion with marks in the array

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/jump-game-iii/)

## Problem

From index `i`, you can jump to `i + arr[i]` or `i - arr[i]` inside the array. Return whether an index with the value 0 can be reached from `start`.

**Example**
```
[4,2,3,0,3,1,2], start = 5 → true
[4,2,3,0,3,1,2], start = 0 → true
[3,0,2,1,2], start = 2     → false
```

**Constraints**
* up to `5 * 10^4` numbers

## Approach: Recursion with marks in the array

> Follow both jumps and make visited values negative.

**Depth-first search.** The sign serves as the mark, so no second array is needed; the input is changed. A visited or outside index ends this way.

* Time: **O(n)** — each index at most once.
* Space: **O(n)** — recursion depth in the worst case.

## Project layout

| Path | Contents |
|------|----------|
| `src/jump_game_three.h` | Interface, with who frees what |
| `src/jump_game_three.c` | Solution |
| `tests/test_jump_game_three.c` | Tests |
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

* [v2-breadth-first-search](../v2-breadth-first-search/README.md): Breadth-first search (`O(n)` time, `O(n)` space)
