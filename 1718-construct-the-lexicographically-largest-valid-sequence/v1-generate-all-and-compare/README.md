# 1718. Construct the Lexicographically Largest Valid Sequence — v1: Generate all and compare

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/construct-the-lexicographically-largest-valid-sequence/)

## Problem

Build a sequence from the numbers `1 … n`: 1 occurs once, every other number `i` occurs twice at the distance `i`. Return the lexicographically largest one.

**Example**
```
n = 3 → [3,1,2,3,2]
n = 5 → [5,3,1,4,3,5,2,4,2]
```

**Constraints**
* `1 <= n <= 20`

## Approach: Generate all and compare

> Place each number at every possible position and keep the largest sequence.

**Exhaustive search.** Go through the numbers from `n` down to 1 and try all positions for each. Every solution is compared with the best one. This is only useful for small `n`.

* Time: **O((2n)^n)** — up to `2n` positions for each number.
* Space: **O(n)** — two sequences and the recursion.

## Project layout

| Path | Contents |
|------|----------|
| `src/distanced_sequence.h` | Interface, with who frees what |
| `src/distanced_sequence.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_distanced_sequence.c` | Tests |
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

* [v2-largest-number-first](../v2-largest-number-first/README.md): Largest number first (`O(n!)` time, `O(n)` space)
