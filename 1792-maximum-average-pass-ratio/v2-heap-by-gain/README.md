# 1792. Maximum Average Pass Ratio — v2: Heap by gain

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

## Approach: Heap by gain

> Each extra student goes to the class where the ratio grows the most.

**Greedy with falling gains.** One more student raises the ratio of a class by `(p+1)/(t+1) - p/t`. This gain gets smaller with every student in the same class, so always taking the largest gain is the best choice. A heap finds this class and takes it back with its new values.

* Time: **O((n + e) log n)** — `e` extra students.
* Space: **O(n)** — the heap.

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

* [v1-compare-all-classes-each-time](../v1-compare-all-classes-each-time/README.md): Compare all classes each time (`O(n · e)` time, `O(n)` space)
