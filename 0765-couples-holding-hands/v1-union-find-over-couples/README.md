# 765. Couples Holding Hands — v1: Union find over couples

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/couples-holding-hands/)

## Problem

`2n` people sit in a row of sofas for two. Person `2k` and person `2k + 1` are a couple. Return the fewest swaps of two people so that each couple shares a sofa.

**Example**
```
[0,2,1,3] → 1
[3,2,0,1] → 0
```

**Constraints**
* `2 <= n <= 30`

## Approach: Union find over couples

> People on one sofa connect their couples; each group of k couples needs k − 1 swaps.

**Count connections.** Couples are nodes and each sofa joins the couples of its two people. A union that joins two different groups stands for one swap.

* Time: **O(n log n)** — `n` unions with path halving.
* Space: **O(n)** — the parent array.

## Project layout

| Path | Contents |
|------|----------|
| `src/couples_holding_hands.h` | Interface, with who frees what |
| `src/couples_holding_hands.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_couples_holding_hands.c` | Tests |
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

* [v2-swap-the-partner-next-to-you](../v2-swap-the-partner-next-to-you/README.md): Swap the partner next to you (`O(n)` time, `O(n)` space)
