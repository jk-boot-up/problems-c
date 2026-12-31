# 832. Flipping an Image — v2: Swap and invert together

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/flipping-an-image/)

## Problem

Reverse each row of the binary matrix, then replace every 0 by 1 and every 1 by 0. Return the result.

**Example**
```
[[1,1,0],[1,0,1],[0,0,0]] → [[1,0,0],[0,1,0],[1,1,1]]
```

**Constraints**
* `1 <= n <= 20`

## Approach: Swap and invert together

> Reversing a row and inverting it can be done in one step with two pointers.

**Two pointers per row.** Take the values at both ends, write each one inverted to the other side and move inwards. `x ^ 1` inverts a bit. In the middle of an odd row, both pointers meet, and the value is simply inverted.

* Time: **O(n²)** — each cell once.
* Space: **O(1)** — in place.

## Project layout

| Path | Contents |
|------|----------|
| `src/flip_image.h` | Interface, with who frees what |
| `src/flip_image.c` | Solution |
| `tests/test_flip_image.c` | Tests |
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

* [v1-new-matrix](../v1-new-matrix/README.md): New matrix (`O(n²)` time, `O(n²)` space)
