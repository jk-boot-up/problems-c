# 432. All O`one Data Structure — v2: Linked list of count buckets

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/all-oone-data-structure/)

## Problem

Keep a count per string with `inc(key)`, `dec(key)` (a key at 0 disappears), `getMaxKey()` and `getMinKey()` (any such key, or `""`), each in O(1) average time.

**Example**
```
inc("hello"), inc("hello"), getMaxKey() → "hello", getMinKey() → "hello"
inc("leet"), getMaxKey() → "hello", getMinKey() → "leet"
```

**Constraints**
* up to `5 * 10^4` calls

## Approach: Linked list of count buckets

> Counts change by one, so a key only ever moves to a neighbouring bucket in a sorted linked list.

**Buckets in order.** A doubly linked list of buckets is sorted by count; each bucket holds a linked list of the keys with that count, and a map finds the node of a key, which knows its bucket. `inc` moves the key to the next bucket,
creating it if its count is not exactly one higher; `dec` does the same to the left. Empty buckets are unlinked, so the ends of the list always hold
the minimum and the maximum.

* Time: **O(1)** — average, per call.
* Space: **O(n)** — keys and buckets.

## Project layout

| Path | Contents |
|------|----------|
| `src/all_one.h` | Interface, with who frees what |
| `src/all_one.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_all_one.c` | Tests |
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

* [v1-hash-map-with-a-scan](../v1-hash-map-with-a-scan/README.md): Hash map with a scan (`O(n)` time, `O(n)` space)
