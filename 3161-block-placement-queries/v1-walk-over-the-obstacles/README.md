# 3161. Block Placement Queries — v1: Walk over the obstacles

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Segment Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/block-placement-queries/)

## Problem

On a number line starting at 0, handle two kinds of query: `[1, x]` builds an obstacle at `x`; `[2, x, sz]` asks whether a block of size `sz` can be placed somewhere within
`[0, x]` without crossing an obstacle (touching is fine). Return the answers to the second kind.

**Example**
```
[[1,2],[2,3,3],[2,3,1],[2,2,2]]         → [false,true,true]
[[1,7],[2,7,6],[1,2],[2,7,5],[2,7,6]]   → [true,true,false]
```

**Constraints**
* `1 <= queries.length <= 1.5 * 10^5`, `x, sz <= 5 * 10^4`

## Approach: Walk over the obstacles

> Keep obstacles sorted and, for each question, walk from 0 to x looking for a big enough gap.

**Direct scan.** A sorted array keeps the obstacles in order. For a question, visit those up to `x`, compare consecutive distances with `sz`, and check the last stretch.

* Time: **O(q²)** — a question may pass every obstacle.
* Space: **O(q)** — the obstacles.

## Project layout

| Path | Contents |
|------|----------|
| `src/block_placement_queries.h` | Interface, with who frees what |
| `src/block_placement_queries.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_block_placement_queries.c` | Tests |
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

* [v2-sorted-obstacles-with-a-tree-of-gaps](../v2-sorted-obstacles-with-a-tree-of-gaps/README.md): Sorted obstacles with a tree of gaps (`O(q log M)` time, `O(M)` space)
