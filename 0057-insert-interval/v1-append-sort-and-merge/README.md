# 57. Insert Interval — v1: Append, sort and merge

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Intervals &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/insert-interval/)

## Problem

`intervals` is sorted by start and non-overlapping. Insert `newInterval` and merge where needed, so the result is still
sorted and non-overlapping. Return the result.

**Example 1**
```
Input:  intervals = [[1,3],[6,9]], newInterval = [2,5]
Output: [[1,5],[6,9]]
```

**Example 2**
```
Input:  intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]
Output: [[1,2],[3,10],[12,16]]
```

**Constraints**
* `0 <= intervals.length <= 10^4`; `0 <= start <= end <= 10^5`

## Approach: Append, sort and merge

> Treat the new interval like all others and merge everything.

**Reduce to a known problem.** After adding the new interval, this is "Merge Intervals": sort by start and extend the last result while the next one overlaps. It does not use that the input is sorted.

* Time: **O(n log n)** — sorting.
* Space: **O(n)** — the extended list.

## Project layout

| Path | Contents |
|------|----------|
| `src/insert_interval.h` | Interface, with who frees what |
| `src/insert_interval.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_insert_interval.c` | Tests |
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

* [v2-three-phase-linear-scan](../v2-three-phase-linear-scan/README.md): Three-phase linear scan (`O(n)` time, `O(n)` space)
