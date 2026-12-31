# 705. Design HashSet — v3: One bit per possible key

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

## Approach: One bit per possible key

> Use the key itself as the position in a bit field.

**Direct addressing.** The problem limits the keys to 0 … 1,000,000. One `uint64_t` stores 64 keys, so about 125 KB are enough for all of them. No collisions, no resizing.

* Time: **O(1)** — one access per operation.
* Space: **O(R)** — one bit for each of the `R` possible keys, even if the set is empty.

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
* [v2-separate-chaining-with-resizing](../v2-separate-chaining-with-resizing/README.md): Separate chaining with resizing (`O(1)` time, `O(n)` space)
