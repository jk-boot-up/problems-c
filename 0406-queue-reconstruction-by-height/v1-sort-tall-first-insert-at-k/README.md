# 406. Queue Reconstruction by Height — v1: Sort tall-first, insert at k

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/queue-reconstruction-by-height/)

## Problem

Each person is `[h, k]`: height `h`, and exactly `k` people **in front** of them have height `>= h`. Reconstruct the queue from a shuffled
list.

**Example**
```
[[7,0],[4,4],[7,1],[5,0],[6,1],[5,2]] → [[5,0],[7,0],[5,2],[6,1],[4,4],[7,1]]
```

**Constraints**
* `1 <= n <= 2000`; a valid queue always exists

## Approach: Sort tall-first, insert at k

> Place the tallest people first; a shorter person inserted later at index k does not disturb anyone taller.

**Tall first.** Sort by height descending, and by `k` ascending for equal heights. Insert each person at index `k` of the result. Everyone
already placed is at least as tall, so exactly `k` of them end up in front; people inserted later are shorter and invisible to them.

* Time: **O(n²)** — list insertions.
* Space: **O(n)** — the result list.

## Project layout

| Path | Contents |
|------|----------|
| `src/queue_reconstruction.h` | Interface, with who frees what |
| `src/queue_reconstruction.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_queue_reconstruction.c` | Tests |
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

* [v2-fill-the-free-places](../v2-fill-the-free-places/README.md): Fill the free places (`O(n²)` time, `O(n)` space)
