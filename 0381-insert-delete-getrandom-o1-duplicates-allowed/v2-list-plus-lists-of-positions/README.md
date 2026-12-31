# 381. Insert Delete GetRandom O(1) - Duplicates allowed — v2: List plus lists of positions

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/insert-delete-getrandom-o1-duplicates-allowed/)

## Problem

Design a collection that may hold duplicates, with average O(1) `insert(val)` (true if `val` was not present), `remove(val)` (removes one copy; true if it was present) and `getRandom()` (each element equally likely, so more copies mean a higher chance).

**Example**
```
insert(1) → true, insert(1) → false, insert(2) → true
getRandom() → 1 with probability 2/3, remove(1) → true, getRandom() → 1 or 2
```

**Constraints**
* up to `2 * 10^5` calls

## Approach: List plus lists of positions

> Fill the hole of a removed value with the last element, and keep a list of positions for each value.

**Swap with the last.** A list allows random access. For every value, a second list stores all its positions, and every element knows its place in that list. To remove, take the last position of the value, move the last element there, and update its entry among the positions; then drop the end of the list.

* Time: **O(1)** — average, per call.
* Space: **O(n)** — list and positions.

## Project layout

| Path | Contents |
|------|----------|
| `src/randomized_collection.h` | Interface, with who frees what |
| `src/randomized_collection.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_randomized_collection.c` | Tests |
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

* [v1-plain-list](../v1-plain-list/README.md): Plain list (`O(n)` time, `O(n)` space)
