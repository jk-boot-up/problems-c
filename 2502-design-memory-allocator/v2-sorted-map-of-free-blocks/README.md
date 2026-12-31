# 2502. Design Memory Allocator — v2: Sorted map of free blocks

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/design-memory-allocator/)

## Problem

A memory array has `n` free units. `allocate(size, mID)` takes the leftmost run of `size` free units for `mID` and returns its start, or `-1`.
`freeMemory(mID)` frees all units owned by `mID` and returns how many there were.

**Example**
```
n = 10: allocate(1,1) → 0, allocate(1,2) → 1, allocate(1,3) → 2
freeMemory(2) → 1, allocate(3,4) → 3, allocate(1,1) → 1
allocate(1,1) → 6, freeMemory(1) → 3, allocate(10,2) → -1, freeMemory(7) → 0
```

**Constraints**
* `1 <= n, size, mID <= 1000`, up to `1000` calls

## Approach: Sorted map of free blocks

> Keep free blocks ordered by start; allocate from the first that fits and merge neighbours when memory is freed.

**Blocks, not units.** An array holds the start and length of each free block, sorted by start. Allocation walks the blocks from the left and carves the request off the
first one long enough. A map from `mID` to its blocks makes freeing direct; each freed block is merged with a free block that touches it on
either side.

* Time: **O(b)** — per allocation over `b` free blocks; freeing searches in O(log b) per block, and `memmove` shifts up to `b` entries.
* Space: **O(b)** — the free and used blocks.

## Project layout

| Path | Contents |
|------|----------|
| `src/memory_allocator.h` | Interface, with who frees what |
| `src/memory_allocator.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_memory_allocator.c` | Tests |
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

* [v1-array-of-owners](../v1-array-of-owners/README.md): Array of owners (`O(n)` time, `O(n)` space)
