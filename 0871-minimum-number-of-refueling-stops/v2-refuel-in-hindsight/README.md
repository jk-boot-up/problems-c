# 871. Minimum Number of Refueling Stops — v2: Refuel in hindsight

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-number-of-refueling-stops/)

## Problem

A car starts with `startFuel` litres and uses one per mile. Station `[position, fuel]` lies on the way; a stop takes all its fuel. Return the fewest stops needed to reach `target` miles, or -1.

**Example**
```
target = 100, startFuel = 10, [[10,60],[20,30],[30,30],[60,40]] → 2
target = 100, startFuel = 1,  [[10,100]]                        → -1
target = 1,   startFuel = 1,  []                                → 0
```

**Constraints**
* up to 500 stations, sorted by position

## Approach: Refuel in hindsight

> Drive on until the tank is empty, then use the biggest station already passed.

**Decide later.** Put the fuel of every station passed into a max-heap without counting a stop. When the fuel does not reach the next station (or the target), take the largest amount from the heap: that is one stop. If the heap is empty, the car is
stranded.

* Time: **O(n log n)** — each station enters and leaves the heap once.
* Space: **O(n)** — the heap.

## Project layout

| Path | Contents |
|------|----------|
| `src/refueling_stops.h` | Interface, with who frees what |
| `src/refueling_stops.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `tests/test_refueling_stops.c` | Tests |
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

* [v1-dp-over-the-number-of-stops](../v1-dp-over-the-number-of-stops/README.md): DP over the number of stops (`O(n²)` time, `O(n)` space)
