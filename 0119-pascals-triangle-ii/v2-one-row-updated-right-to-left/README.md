# 119. Pascal's Triangle II — v2: One row, updated right to left

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/pascals-triangle-ii/)

## Problem

Return row `rowIndex` (0-based) of Pascal's triangle.

**Example**
```
3 → [1,3,3,1],   0 → [1],   1 → [1,1]
```

**Constraints**
* `0 <= rowIndex <= 33`

**Follow-up:** O(rowIndex) extra space.

## Approach: One row, updated right to left

> Update one row in place from right to left: row[j] += row[j − 1].

**In-place update.** Start with `[1]`. For each new row, append 1 and update `j` from right to left with `row[j] += row[j-1]`, so each
update still reads the previous row's values.

* Time: **O(k²)** — k rows of up to k updates.
* Space: **O(k)** — the single row.

## Project layout

| Path | Contents |
|------|----------|
| `src/pascals_triangle_ii.h` | Interface, with who frees what |
| `src/pascals_triangle_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_pascals_triangle_ii.c` | Tests |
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

* [v1-build-the-whole-triangle](../v1-build-the-whole-triangle/README.md): Build the whole triangle (`O(k²)` time, `O(k²)` space)
* [v3-direct-formula](../v3-direct-formula/README.md): Direct formula (`O(k)` time, `O(k)` space)
