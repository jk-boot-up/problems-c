# 1146. Snapshot Array — v2: History per index with binary search

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/snapshot-array/)

## Problem

Implement an array of the given `length`, all zeros at first, with `set(index, val)`, `snap()` which returns the id of the snapshot just taken
(0, 1, 2, …), and `get(index, snap_id)` which returns the value the index had in that snapshot.

**Example**
```
length = 3: set(0,5), snap() → 0, set(0,6), get(0,0) → 5
```

**Constraints**
* `1 <= length <= 5 * 10^4`, up to `5 * 10^4` calls

## Approach: History per index with binary search

> Save only what changes: each index keeps its own list of (snapshot id, value) and reads binary search it.

**Versions per index.** Setting a value appends `(current snap id, value)` to that index's history, or overwrites the last entry if it belongs to the
same snapshot. A snapshot only increments a counter. To read, find the last entry whose id is at most `snap_id`.

* Time: **O(log s)** — a get over `s` saved versions; set and snap are O(1).
* Space: **O(length + sets)** — only changes are stored.

## Project layout

| Path | Contents |
|------|----------|
| `src/snapshot_array.h` | Interface, with who frees what |
| `src/snapshot_array.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_snapshot_array.c` | Tests |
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

* [v1-copy-the-array-on-every-snap](../v1-copy-the-array-on-every-snap/README.md): Copy the array on every snap (`O(length)` time, `O(length · snaps)` space)
