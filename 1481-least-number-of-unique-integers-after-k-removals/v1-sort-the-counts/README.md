# 1481. Least Number of Unique Integers after K Removals — v1: Sort the counts

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/least-number-of-unique-integers-after-k-removals/)

## Problem

Remove exactly `k` elements from `arr`. Return the smallest possible number of different values that remain.

**Example**
```
[5,5,4], k = 1         → 1
[4,3,1,1,3,3,2], k = 3 → 2
```

**Constraints**
* `1 <= arr.length <= 10^5`, `0 <= k <= arr.length`

## Approach: Sort the counts

> Sort the frequencies and remove the smallest ones as long as possible.

**Greedy.** Subtract the counts from `k` in increasing order. The first one that does not fit ends the process.

* Time: **O(n log n)** — sorting the counts.
* Space: **O(n)** — map and list.

## Project layout

| Path | Contents |
|------|----------|
| `src/least_unique_integers.h` | Interface, with who frees what |
| `src/least_unique_integers.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_least_unique_integers.c` | Tests |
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

* [v2-remove-rare-values-first-with-buckets](../v2-remove-rare-values-first-with-buckets/README.md): Remove rare values first, with buckets (`O(n)` time, `O(n)` space)
