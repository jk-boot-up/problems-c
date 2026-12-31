# 827. Making A Large Island — v2: Label islands, then test each zero

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/making-a-large-island/)

## Problem

In an `n x n` grid of 0s and 1s you may change at most one `0` to `1`. Return the size of the largest island (4-directional) you can get.

**Example**
```
[[1,0],[0,1]] → 3
[[1,1],[1,0]] → 4
[[1,1],[1,1]] → 4
```

**Constraints**
* `1 <= n <= 500`

## Approach: Label islands, then test each zero

> Give every island an id and a size; flipping a 0 joins the distinct islands around it.

**Precompute sizes.** Flood each island once, writing an id (2, 3, …) into its cells and storing its size. For each `0`, look at its four neighbours, add the
sizes of the *different* ids found, plus one for the flipped cell. If there is no `0`, the whole grid is the answer.

* Time: **O(n²)** — each cell is flooded once and checked once.
* Space: **O(n²)** — ids and recursion.

## Project layout

| Path | Contents |
|------|----------|
| `src/making_a_large_island.h` | Interface, with who frees what |
| `src/making_a_large_island.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_making_a_large_island.c` | Tests |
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

* [v1-flip-each-zero-and-flood](../v1-flip-each-zero-and-flood/README.md): Flip each zero and flood (`O(n^4)` time, `O(n²)` space)
