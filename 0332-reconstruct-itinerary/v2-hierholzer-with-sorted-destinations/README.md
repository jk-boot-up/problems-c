# 332. Reconstruct Itinerary — v2: Hierholzer with sorted destinations

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Graph General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reconstruct-itinerary/)

## Problem

Given airline `tickets[i] = [from, to]`, use **all** tickets exactly once to build an itinerary starting at `"JFK"`. If several are valid,
return the lexicographically smallest. At least one valid itinerary exists.

**Example**
```
[["MUC","LHR"],["JFK","MUC"],["SFO","SJC"],["LHR","SFO"]] → ["JFK","MUC","LHR","SFO","SJC"]
[["JFK","SFO"],["JFK","ATL"],["SFO","ATL"],["ATL","JFK"],["ATL","SFO"]] → ["JFK","ATL","JFK","SFO","ATL","SFO"]
```

**Constraints**
* `1 <= tickets.length <= 300`

## Approach: Hierholzer with sorted destinations

> Hierholzer's algorithm: take the smallest unused ticket each time; airports are added when they run out of tickets, giving the route in reverse.

**Eulerian path.** Map each airport to a min-heap of destinations; the three letters of a code make up the number that is the heap key. With an explicit stack,
keep flying the smallest unused ticket from the top airport; when an airport has no tickets left, pop it onto the front of the answer.
Dead ends are therefore placed last, which is why the greedy choice still uses every ticket.

* Time: **O(E log E)** — each ticket is pushed and popped from a heap once.
* Space: **O(E)** — the graph and the stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/reconstruct_itinerary.h` | Interface, with who frees what |
| `src/reconstruct_itinerary.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_reconstruct_itinerary.c` | Tests |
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

* [v1-try-the-tickets-in-order](../v1-try-the-tickets-in-order/README.md): Try the tickets in order (`O(d^E)` time, `O(E)` space)
