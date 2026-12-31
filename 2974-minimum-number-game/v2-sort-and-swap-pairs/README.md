# 2974. Minimum Number Game — v2: Sort and swap pairs

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Sorting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-number-game/)

## Problem

In every round, Alice removes the smallest number, then Bob removes the next smallest one. After that, Bob appends his number to `arr` first, then Alice appends hers. This goes on until `nums` is empty. Return `arr`.

**Example**
```
[5,4,2,3] → [3,2,5,4]
[2,5]     → [5,2]
```

**Constraints**
* `2 <= n <= 100`, `n` even

## Approach: Sort and swap pairs

> Each round takes the two smallest numbers and writes them in reverse order.

**The rounds are neighbouring pairs.** After sorting, round `i` uses the numbers at `2i` and `2i + 1`. Swapping the two gives the order of the result.

* Time: **O(n log n)** — sorting, then one pass.
* Space: **O(n)** — the sorted copy.

## Project layout

| Path | Contents |
|------|----------|
| `src/number_game.h` | Interface, with who frees what |
| `src/number_game.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_number_game.c` | Tests |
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

* [v1-search-the-smallest-number-each-time](../v1-search-the-smallest-number-each-time/README.md): Search the smallest number each time (`O(n²)` time, `O(n)` space)
