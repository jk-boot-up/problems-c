# 2276. Count Integers in Intervals — v1: List of intervals

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-integers-in-intervals/)

## Problem

`add(left, right)` adds the interval `[left, right]` to a set of intervals. `count()` returns how many whole numbers lie in at least one interval.

**Example**
```
add(2,3), add(7,10), count() → 6
add(5,8), count() → 8
```

**Constraints**
* numbers up to `10^9`, up to `10^5` calls

## Approach: List of intervals

> Compare the new interval with every stored one.

**Without sorting.** All overlapping intervals leave the list and extend the new one. Since the stored intervals are disjoint, one pass is enough.

* Time: **O(n)** — for `add`; `count` takes O(1).
* Space: **O(n)** — the intervals.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_intervals.h` | Interface, with who frees what |
| `src/count_intervals.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_count_intervals.c` | Tests |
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

* [v2-sorted-array-of-separate-intervals](../v2-sorted-array-of-separate-intervals/README.md): Sorted array of separate intervals (`O(n)` time, `O(n)` space)
