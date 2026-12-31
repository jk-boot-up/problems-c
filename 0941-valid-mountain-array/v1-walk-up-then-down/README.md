# 941. Valid Mountain Array — v1: Walk up, then down

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/valid-mountain-array/)

## Problem

An array is a mountain if it has at least 3 elements, first rises strictly and then falls strictly, both at least once. Return whether `arr` is one.

**Example**
```
[2,1]     → false
[3,5,5]   → false
[0,3,2,1] → true
```

**Constraints**
* `1 <= arr.length <= 10^4`

## Approach: Walk up, then down

> A single pointer climbs to the peak and descends on the other side.

**One walk.** After climbing, the pointer must have left the start and not reached the end. After the descent, it must stand at the last index.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/valid_mountain.h` | Interface, with who frees what |
| `src/valid_mountain.c` | Solution |
| `tests/test_valid_mountain.c` | Tests |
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

* [v2-climb-from-both-sides](../v2-climb-from-both-sides/README.md): Climb from both sides (`O(n)` time, `O(1)` space)
