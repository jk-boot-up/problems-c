# 1606. Find Servers That Handled Most Number of Requests — v2: Two heaps

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-servers-that-handled-most-number-of-requests/)

## Problem

Request `i` arrives at `arrival[i]` and takes `load[i]`. It goes to server `i % k` if this one is free, otherwise to the next free one in circular order; if all are busy, it is dropped. Return all servers that handled the most requests, in any order.

**Example**
```
k = 3, arrival = [1,2,3,4,5], load = [5,2,3,3,3] → [1]
k = 3, arrival = [1,2,3], load = [10,12,11]      → [0,1,2]
```

**Constraints**
* up to `10^5` servers and requests, arrival strictly increasing

## Approach: Two heaps

> One heap releases finished servers, the other one finds the next free one in the circle.

**Turn instead of number.** Busy servers lie in a heap by their end time. Before each request, all servers that have finished move to the heap of free ones. There, the key of server `s` is its next turn: the first request number `r >= i` with `r % k = s`. So the smallest key belongs to the next free server in the circle. Keys never get out of date, because request `i` itself takes the server with the key `i` if there is one.

* Time: **O((n + k) log k)** — every request moves one server between the two heaps.
* Space: **O(k)** — each server is in one of them.

## Project layout

| Path | Contents |
|------|----------|
| `src/busiest_servers.h` | Interface, with who frees what |
| `src/busiest_servers.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_busiest_servers.c` | Tests |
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

* [v1-ask-one-server-after-another](../v1-ask-one-server-after-another/README.md): Ask one server after another (`O(n · k)` time, `O(k)` space)
