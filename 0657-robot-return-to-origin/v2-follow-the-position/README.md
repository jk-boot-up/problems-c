# 657. Robot Return to Origin — v2: Follow the position

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Simulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/robot-return-to-origin/)

## Problem

A robot starts at (0, 0) and moves by `U`, `D`, `L`, `R`. Return whether it ends at (0, 0).

**Example**
```
"UD" → true
"LL" → false
```

**Constraints**
* `1 <= moves.length <= 2 * 10^4`

## Approach: Follow the position

> The robot is back if both coordinates are 0 again.

**Two coordinates.** Change `x` or `y` with every move and compare with the start at the end.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/robot_return_to_origin.h` | Interface, with who frees what |
| `src/robot_return_to_origin.c` | Solution |
| `tests/test_robot_return_to_origin.c` | Tests |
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

* [v1-compare-letter-counts](../v1-compare-letter-counts/README.md): Compare letter counts (`O(n)` time, `O(1)` space)
