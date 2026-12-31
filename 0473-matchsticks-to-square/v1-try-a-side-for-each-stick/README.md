# 473. Matchsticks to Square — v1: Try a side for each stick

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/matchsticks-to-square/)

## Problem

All matchsticks must be used exactly once, without breaking, to form one square. Return whether this is possible.

**Example**
```
[1,1,2,2,2] → true
[3,3,3,3,4] → false
```

**Constraints**
* `1 <= n <= 15`, lengths up to `10^8`

## Approach: Try a side for each stick

> Place the longest sticks first and go back when a side becomes too long.

**Backtracking.** Long sticks first make wrong ways fail early. If two sides are equally full, trying the second one brings nothing new.

* Time: **O(4^n)** — four sides for each stick, far fewer with the two tricks.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/matchstick_square.h` | Interface, with who frees what |
| `src/matchstick_square.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_matchstick_square.c` | Tests |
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

* [v2-dp-over-used-sticks](../v2-dp-over-used-sticks/README.md): DP over used sticks (`O(n · 2^n)` time, `O(2^n)` space)
