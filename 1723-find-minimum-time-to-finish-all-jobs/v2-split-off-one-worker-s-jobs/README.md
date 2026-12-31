# 1723. Find Minimum Time to Finish All Jobs — v2: Split off one worker's jobs

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-minimum-time-to-finish-all-jobs/)

## Problem

Assign each job to exactly one of `k` workers. Return the smallest possible maximum working time of a worker.

**Example**
```
[3,2,3], k = 3     → 3
[1,2,4,7,8], k = 2 → 11   (1+2+8 and 4+7)
```

**Constraints**
* `1 <= k <= n <= 12`

## Approach: Split off one worker's jobs

> For each set of jobs, the last worker takes some subset and the others share the rest.

**DP over subsets.** `time[mask]` is the best maximum for the jobs in `mask` with the workers so far. One more worker takes a subset `mine` of `mask`; the result is the larger one of `sum[mine]` and `time[mask - mine]` before. `(mine - 1) & mask` goes through all subsets. Going through the masks downwards allows one single table.

* Time: **O(k · 3^n)** — each job is outside, with this worker, or with the others.
* Space: **O(2^n)** — sums and times.

## Project layout

| Path | Contents |
|------|----------|
| `src/finish_all_jobs.h` | Interface, with who frees what |
| `src/finish_all_jobs.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_finish_all_jobs.c` | Tests |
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

* [v1-assign-job-by-job](../v1-assign-job-by-job/README.md): Assign job by job (`O(k^n)` time, `O(n + k)` space)
