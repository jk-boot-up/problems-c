# 2038. Remove Colored Pieces if Both Neighbors are the Same Color — v1: Play the game

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/remove-colored-pieces-if-both-neighbors-are-the-same-color/)

## Problem

Pieces with the colors `A` and `B` lie in a line. Alice may only remove an `A` whose two neighbours are both `A`, Bob only a `B` between two `B`; end pieces stay. Alice begins; who cannot move loses. Return whether Alice wins.

**Example**
```
"AAABABB"     → true
"AA"          → false
"ABBBBBBBAAA" → false
```

**Constraints**
* `1 <= colors.length <= 10^5`

## Approach: Play the game

> Really remove the pieces until somebody cannot move.

**Simulation.** Which piece a player chooses does not matter, so take the first possible one. This confirms the counting argument, but searches the line again for every move.

* Time: **O(n²)** — up to `n` moves with a search each.
* Space: **O(n)** — the current line.

## Project layout

| Path | Contents |
|------|----------|
| `src/colored_pieces.h` | Interface, with who frees what |
| `src/colored_pieces.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_colored_pieces.c` | Tests |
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

* [v2-count-the-moves-of-both](../v2-count-the-moves-of-both/README.md): Count the moves of both (`O(n)` time, `O(1)` space)
