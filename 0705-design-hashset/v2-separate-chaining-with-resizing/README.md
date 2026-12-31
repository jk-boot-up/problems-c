# 705. Design HashSet — v2: Separate chaining with resizing

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/design-hashset/)

## Problem

Design a hash set **without** any built-in hash table library: `add(key)`, `contains(key)`, `remove(key)` (removing a missing key does
nothing).

**Example**
```
add(1); add(2); contains(1) → true; contains(3) → false; add(2); contains(2) → true; remove(2); contains(2) → false
```

**Constraints**
* `0 <= key <= 10^6`; at most `10^4` calls.

## Approach: Separate chaining with resizing

> Buckets of chained keys, indexed by a spread hash; double the bucket array when it gets crowded.

**Buckets + chaining.** A power-of-two array of singly linked lists. `index = (h ^ h >>> 16) & (capacity - 1)`. `add` prepends when the key is
absent and doubles the array once the number of keys exceeds 75% of the bucket count.

* Time: **O(1)** — average per operation.
* Space: **O(n)** — one node per key plus the buckets.

## Project layout

| Path | Contents |
|------|----------|
| `src/design_hash_set.h` | Interface, with who frees what |
| `src/design_hash_set.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_design_hash_set.c` | Tests |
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

* [v1-unsorted-list](../v1-unsorted-list/README.md): Unsorted list (`O(n)` time, `O(n)` space)
* [v3-one-bit-per-possible-key](../v3-one-bit-per-possible-key/README.md): One bit per possible key (`O(1)` time, `O(R)` space)
