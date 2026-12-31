# 749. Contain Virus — v2: Simulate day by day

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/contain-virus/)

## Problem

Infected cells (1) spread every night to all neighbouring healthy cells (0) unless a wall is in between. Each day, one region can be surrounded completely with walls: the one that would infect the most healthy cells next. Return the number of walls used until the virus is contained or everything is infected.

**Example**
```
[[0,1,0,0,0,0,0,1],[0,1,0,0,0,0,0,1],[0,0,0,0,0,0,0,1],[0,0,0,0,0,0,0,0]] → 10
[[1,1,1],[1,0,1],[1,1,1]]                                                 → 4
```

**Constraints**
* up to `50 × 50` cells; the region to choose is always unique

## Approach: Simulate day by day

> Find all regions, isolate the one that threatens most cells, and let the others grow.

**Three steps per day.** (1) Flood fill finds each region, the different healthy cells it threatens, and the number of walls: one per border between an infected and a healthy cell, so one healthy cell can need several. (2) Mark the most dangerous region as isolated (-1) and count its walls. (3) All other regions infect their threatened cells.

* Time: **O(d · m · n)** — `d` days, at most about `m + n`.
* Space: **O(m · n)** — marks and lists of cells.

## Project layout

| Path | Contents |
|------|----------|
| `src/contain_virus.h` | Interface, with who frees what |
| `src/contain_virus.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_contain_virus.c` | Tests |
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

* [v1-regions-as-sets-of-a-union-find](../v1-regions-as-sets-of-a-union-find/README.md): Regions as sets of a union-find (`O(d · m · n)` time, `O(m · n)` space)
