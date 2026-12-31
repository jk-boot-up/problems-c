# 39. Combination Sum — v2: Sorted backtracking

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/combination-sum/)

## Problem

Given **distinct** positive `candidates` and a `target`, return all unique combinations whose sum is `target`. Each candidate may be
used **any number of times**. Two combinations are different if some number is used a different number of times.

**Example**
```
Input:  candidates = [2,3,6,7], target = 7
Output: [[2,2,3],[7]]
```

**Constraints**
* `1 <= candidates.length <= 30`; `2 <= candidates[i] <= 40`; `1 <= target <= 40`

## Approach: Sorted backtracking

> Try candidates in sorted order, allowing reuse; stop a branch as soon as a candidate exceeds what remains.

**Backtracking from a start index.** Sort the candidates. `bt(start, remaining)`: if `remaining == 0`, record the path. Otherwise for
`i >= start`, break once `candidates[i] > remaining`; else push it and recurse with the **same** `i` (reuse allowed).

* Time: **O(N^(T/M))** — roughly, with T the target and M the smallest candidate (the depth of the search tree).
* Space: **O(T/M)** — the recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/combination_sum.h` | Interface, with who frees what |
| `src/combination_sum.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_combination_sum.c` | Tests |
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

* [v1-build-up-by-sums](../v1-build-up-by-sums/README.md): Build up by sums (`O(T · C)` time, `O(T · C)` space)
