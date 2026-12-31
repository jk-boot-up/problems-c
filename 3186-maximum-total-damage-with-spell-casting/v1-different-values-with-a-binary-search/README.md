# 3186. Maximum Total Damage With Spell Casting — v1: Different values with a binary search

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-total-damage-with-spell-casting/)

## Problem

If a spell with damage `d` is cast, no spell with damage `d - 2`, `d - 1`, `d + 1` or `d + 2` may be cast; equal ones are allowed. Return the largest total damage.

**Example**
```
[1,1,3,4] → 6   (1 + 1 + 4)
[7,1,6,6] → 13  (1 + 6 + 6)
```

**Constraints**
* `1 <= power.length <= 10^5`, `1 <= power[i] <= 10^9`

## Approach: Different values with a binary search

> Keep the best result for each different value and search the last allowed one.

**Two arrays.** Sorting brings the copies together. One array holds the different values, the other one the best total up to each of them. A binary search for `d - 3` finds the last value that does not conflict.

* Time: **O(n log n)** — sorting, and a search per different value.
* Space: **O(n)** — the sorted copy and two arrays.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_spell_damage.h` | Interface, with who frees what |
| `src/maximum_spell_damage.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_spell_damage.c` | Tests |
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

* [v2-sorted-values-with-a-second-pointer](../v2-sorted-values-with-a-second-pointer/README.md): Sorted values with a second pointer (`O(n log n)` time, `O(n)` space)
