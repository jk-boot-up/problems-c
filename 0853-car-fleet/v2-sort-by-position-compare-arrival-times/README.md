# 853. Car Fleet — v2: Sort by position, compare arrival times

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/car-fleet/)

## Problem

Cars on a one-lane road drive toward `target`. Car `i` starts at `position[i]` with speed `speed[i]`. A faster car that catches a slower
one slows down and they move together as a **fleet**. Return the number of fleets that reach the target.

**Example**
```
target = 12, position = [10,8,0,5,3], speed = [2,4,1,1,3] → 3
```

**Constraints**
* `1 <= n <= 10^5`; positions are distinct and `< target`.

## Approach: Sort by position, compare arrival times

> Sort cars from closest to the target; a car that would arrive no later than the fleet ahead joins it.

**Arrival times.** Sort cars by position, closest to the target first. Each car's solo arrival time is `(target - position) / speed`. Walk
from the front: if a car's time is greater than the current fleet's time, it can never catch up and starts a new fleet; otherwise it joins.

* Time: **O(n log n)** — sorting.
* Space: **O(n)** — the sorted order.

## Project layout

| Path | Contents |
|------|----------|
| `src/car_fleet.h` | Interface, with who frees what |
| `src/car_fleet.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_car_fleet.c` | Tests |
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

* [v1-count-slower-cars-ahead](../v1-count-slower-cars-ahead/README.md): Count slower cars ahead (`O(n²)` time, `O(1)` space)
