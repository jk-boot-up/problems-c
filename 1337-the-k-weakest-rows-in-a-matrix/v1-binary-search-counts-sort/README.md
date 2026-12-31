# 1337. The K Weakest Rows in a Matrix — v1: Binary search counts + sort

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/the-k-weakest-rows-in-a-matrix/)

## Problem

Each row of a binary matrix has its soldiers (`1`) before its civilians (`0`). Row `i` is weaker than row `j` if it has fewer soldiers,
or the same number and `i < j`. Return the indices of the `k` weakest rows, weakest first.

**Example**
```
[[1,1,0,0,0],
 [1,1,1,1,0],
 [1,0,0,0,0],
 [1,1,0,0,0],
 [1,1,1,1,1]], k = 3 → [2,0,3]
```

**Constraints**
* `2 <= m, n <= 100`, `1 <= k <= m`

## Approach: Binary search counts + sort

> Soldiers (1s) come first in each row, so binary search counts them; then sort rows by (count, index).

**Count, then order.** Binary search each row for the first `0`; its index is the soldier count. Encode each row as `count * m + index`
so a plain integer sort orders by count, then by index, and take the first `k`.

* Time: **O(m log n + m log m)** — one binary search per row, then sorting the rows.
* Space: **O(m)** — one entry per row.

## Project layout

| Path | Contents |
|------|----------|
| `src/k_weakest_rows.h` | Interface, with who frees what |
| `src/k_weakest_rows.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_k_weakest_rows.c` | Tests |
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

* [v2-column-by-column](../v2-column-by-column/README.md): Column by column (`O(m · n)` time, `O(1)` space)
