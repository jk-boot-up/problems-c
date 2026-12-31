# 3161. Block Placement Queries — v2: Sorted obstacles with a tree of gaps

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

## Approach: Sorted obstacles with a tree of gaps

> Store at each obstacle the free space just before it; a block fits if the largest gap up to x, or the last partial gap, is big enough.

**Gaps in a segment tree.** A sorted array holds the obstacles. At each obstacle `p`, the tree stores its distance to the previous one. Building at `x` splits one gap: position
`x` gets `x - prev`, and the next obstacle gets `next - x`. For a question, the space is either a full gap ending at an obstacle `<= x` (a
prefix maximum) or the rest between the last obstacle and `x`.

* Time: **O(q log M)** — `M` is the largest coordinate; in addition, each new obstacle shifts the larger ones in the array, which is a single fast `memmove`.
* Space: **O(M)** — the tree.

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

* [v1-walk-over-the-obstacles](../v1-walk-over-the-obstacles/README.md): Walk over the obstacles (`O(q²)` time, `O(q)` space)
