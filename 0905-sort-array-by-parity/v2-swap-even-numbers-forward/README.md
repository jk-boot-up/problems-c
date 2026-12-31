# 905. Sort Array By Parity — v2: Swap even numbers forward

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sort-array-by-parity/)

## Problem

Move all even numbers of `nums` to the front, followed by all odd ones. Any order inside the two parts is accepted.

**Example**
```
[3,1,2,4] → [2,4,1,3] (or another valid order)
```

**Constraints**
* `1 <= nums.length <= 5000`

## Approach: Swap even numbers forward

> Keep the border of the even part; every even number found is swapped to it.

**Partition in place.** `even` is the number of even values placed so far. When the reader finds an even value, swap it with the element at `even` and move the border on.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/sort_array_by_parity.h` | Interface, with who frees what |
| `src/sort_array_by_parity.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_sort_array_by_parity.c` | Tests |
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

* [v1-two-passes-into-a-new-array](../v1-two-passes-into-a-new-array/README.md): Two passes into a new array (`O(n)` time, `O(n)` space)
