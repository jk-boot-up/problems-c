# 1792. Maximum Average Pass Ratio — v1: Compare all classes each time

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-average-pass-ratio/)

## Problem

Class `i` has `total` students, of whom `pass` will pass. Assign `extraStudents` additional students who surely pass, so that the average pass ratio of all classes is as large as possible. Return this average.

**Example**
```
[[1,2],[3,5],[2,2]], extra = 2 → 0.78333
[[2,4],[3,9],[4,5],[2,10]], extra = 4 → 0.53485
```

**Constraints**
* up to `10^5` classes and extra students

## Approach: Compare all classes each time

> Search the largest gain in a loop for every student.

**Without a heap.** The same greedy choice, but every student looks at all classes.

* Time: **O(n · e)** — one search per extra student.
* Space: **O(n)** — copies of the class values.

## Project layout

| Path | Contents |
|------|----------|
| `src/average_pass_ratio.h` | Interface, with who frees what |
| `src/average_pass_ratio.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_average_pass_ratio.c` | Tests |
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

* [v2-heap-by-gain](../v2-heap-by-gain/README.md): Heap by gain (`O((n + e) log n)` time, `O(n)` space)
