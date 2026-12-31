# 1834. Single-Threaded CPU — v1: Scan all tasks each time

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/single-threaded-cpu/)

## Problem

`tasks[i] = [enqueueTime, processingTime]`. An idle CPU takes the available task with the shortest processing time (lowest index on ties) and finishes it without a break. Return the processing order.

**Example**
```
[[1,2],[2,4],[3,2],[4,1]]          → [0,2,3,1]
[[7,10],[7,12],[7,5],[7,4],[7,2]]  → [4,3,2,0,1]
```

**Constraints**
* `1 <= n <= 10^5`, times up to `10^9`

## Approach: Scan all tasks each time

> For each free moment, look through all open tasks for the best one.

**Simulation without a heap.** Among the unfinished tasks that have arrived, choose the shortest. If there is none, jump to the earliest arrival.

* Time: **O(n²)** — up to two scans per task.
* Space: **O(n)** — marks and the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/single_threaded_cpu.h` | Interface, with who frees what |
| `src/single_threaded_cpu.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_single_threaded_cpu.c` | Tests |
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

* [v2-sort-by-arrival-heap-by-duration](../v2-sort-by-arrival-heap-by-duration/README.md): Sort by arrival, heap by duration (`O(n log n)` time, `O(n)` space)
