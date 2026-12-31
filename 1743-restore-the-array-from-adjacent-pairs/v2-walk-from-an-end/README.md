# 1743. Restore the Array From Adjacent Pairs — v2: Walk from an end

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hashmap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/restore-the-array-from-adjacent-pairs/)

## Problem

Every pair of neighbours of a forgotten array of `n` unique numbers is given in `adjacentPairs`, in any order and direction. Return the array (either direction is accepted).

**Example**
```
[[2,1],[3,4],[3,2]]     → [1,2,3,4]
[[4,-2],[1,4],[-3,1]]   → [-2,4,1,-3]
```

**Constraints**
* `2 <= n <= 10^5`

## Approach: Walk from an end

> The numbers form a chain; the two ends appear in only one pair, so start there and follow neighbours.

**Follow the chain.** Map each number to its neighbours. A number with a single neighbour is an end. From there, the next number is always the neighbour that is not the one we came from.

* Time: **O(n)** — build the map and walk once.
* Space: **O(n)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/restore_array_from_pairs.h` | Interface, with who frees what |
| `src/restore_array_from_pairs.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_restore_array_from_pairs.c` | Tests |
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

* [v1-grow-the-chain-from-the-middle](../v1-grow-the-chain-from-the-middle/README.md): Grow the chain from the middle (`O(n²)` time, `O(n)` space)
