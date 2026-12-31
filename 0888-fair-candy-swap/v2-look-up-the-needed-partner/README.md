# 888. Fair Candy Swap — v2: Look up the needed partner

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/fair-candy-swap/)

## Problem

Alice and Bob have boxes with candies and different totals. Each gives one box to the other so that both have the same total afterwards. Return `[Alice's box, Bob's box]`; any valid answer will do.

**Example**
```
alice = [1,1], bob = [2,2] → [1,2]
alice = [1,2], bob = [2,3] → [1,2]
alice = [2], bob = [1,3]   → [2,3]
```

**Constraints**
* up to `10^4` boxes each; an answer exists

## Approach: Look up the needed partner

> The difference of the sums fixes which box Bob must give for each of Alice's.

**Solve for y.** Alice gives `x` and gets `y`: `A - x + y = B - y + x`, so `y = x + (B - A) / 2`. Store Bob's sizes in a set and test each `x`.

* Time: **O(n + m)** — sums, set and one lookup per box.
* Space: **O(m)** — Bob's sizes.

## Project layout

| Path | Contents |
|------|----------|
| `src/fair_candy_swap.h` | Interface, with who frees what |
| `src/fair_candy_swap.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_fair_candy_swap.c` | Tests |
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

* [v1-try-all-pairs](../v1-try-all-pairs/README.md): Try all pairs (`O(n · m)` time, `O(1)` space)
