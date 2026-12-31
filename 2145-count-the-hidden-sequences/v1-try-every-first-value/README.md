# 2145. Count the Hidden Sequences — v1: Try every first value

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-the-hidden-sequences/)

## Problem

`differences[i]` is the difference between neighbouring elements `i + 1` and `i` of a hidden sequence. All its elements lie in `[lower, upper]`. Return how many sequences are possible.

**Example**
```
[1,-3,4], lower = 1, upper = 6       → 2
[3,-4,5,1,-2], lower = -4, upper = 5 → 4
[4,-7,2], lower = 3, upper = 6       → 0
```

**Constraints**
* `1 <= differences.length <= 10^5`, values up to `10^5` in absolute value

## Approach: Try every first value

> Build the sequence for each start and check the borders.

**Brute force.** The start determines everything. Stop as soon as a value leaves the range.

* Time: **O(n · (upper - lower))** — a pass for every start.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/hidden_sequences.h` | Interface, with who frees what |
| `src/hidden_sequences.c` | Solution |
| `tests/test_hidden_sequences.c` | Tests |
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

* [v2-width-of-the-sequence](../v2-width-of-the-sequence/README.md): Width of the sequence (`O(n)` time, `O(1)` space)
