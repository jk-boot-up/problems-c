# 1572. Matrix Diagonal Sum — v2: One pass over rows

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/matrix-diagonal-sum/)

## Problem

Return the sum of a square matrix's primary diagonal and secondary diagonal, counting the shared centre element (odd `n`) only once.

**Example**
```
[[1,2,3],[4,5,6],[7,8,9]] → 25   (1 + 5 + 9 + 3 + 7)
[[1,1,1,1],[1,1,1,1],[1,1,1,1],[1,1,1,1]] → 8
```

**Constraints**
* `1 <= n <= 100`

## Approach: One pass over rows

> Add mat[i][i] and mat[i][n−1−i] for each row; the centre cell of an odd matrix is counted once.

**Both diagonals per row.** Row `i` contributes `mat[i][i]` and `mat[i][n-1-i]`; when those are the same cell (`i == n-1-i`), add it once.

* Time: **O(n)** — two cells per row.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/matrix_diagonal_sum.h` | Interface, with who frees what |
| `src/matrix_diagonal_sum.c` | Solution |
| `tests/test_matrix_diagonal_sum.c` | Tests |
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

* [v1-look-at-all-cells](../v1-look-at-all-cells/README.md): Look at all cells (`O(n²)` time, `O(1)` space)
