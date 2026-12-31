# 40. Combination Sum II — v1: All selections and a set

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/combination-sum-ii/)

## Problem

Find all unique combinations of `candidates` that sum to `target`. Each candidate may be used **once**; the input may contain duplicates,
but the output must not contain duplicate combinations.

**Example**
```
candidates = [10,1,2,7,6,1,5], target = 8 → [[1,1,6],[1,2,5],[1,7],[2,6]]
```

**Constraints**
* `1 <= candidates.length <= 100`; `1 <= target <= 30`

## Approach: All selections and a set

> Take or leave each number and remove duplicate results with a set.

**Subsets with deduplication.** Sort first, so equal selections have the same order. Each number is taken or left; the branch ends when the sum is too large. Since equal numbers are different elements, the same combination can arise several times, and the set keeps only one.

* Time: **O(2ⁿ · n)** — all selections, copied at a hit.
* Space: **O(2ⁿ · n)** — all hits in the set in the worst case.

## Project layout

| Path | Contents |
|------|----------|
| `src/combination_sum_ii.h` | Interface, with who frees what |
| `src/combination_sum_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_combination_sum_ii.c` | Tests |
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

* [v2-sorted-backtracking-with-skips](../v2-sorted-backtracking-with-skips/README.md): Sorted backtracking with skips (`O(2ⁿ · n)` time, `O(n)` space)
