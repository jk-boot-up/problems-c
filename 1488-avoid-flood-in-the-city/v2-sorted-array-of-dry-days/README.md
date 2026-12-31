# 1488. Avoid Flood in The City — v2: Sorted array of dry days

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/avoid-flood-in-the-city/)

## Problem

`rains[i] > 0`: it rains on this lake, which becomes full; a full lake must not get rain again. `rains[i] == 0`: choose one lake to dry. Return an array with -1 for rainy days and the chosen lake for dry days, or an empty array if a flood cannot be avoided. Any valid answer is fine.

**Example**
```
[1,2,3,4]     → [-1,-1,-1,-1]
[1,2,0,0,2,1] → [-1,-1,2,1,-1,-1]
[1,2,0,1,2]   → []
```

**Constraints**
* `1 <= rains.length <= 10^5`

## Approach: Sorted array of dry days

> When it rains on a full lake, use the first dry day after its last rain.

**Decide late.** Keep the unused dry days in an array; new ones come at the end, so it is always sorted. When a full lake gets rain again, it must have been dried after its last rain: take the earliest such day. Later days stay available, since they can serve more lakes. If there is none, a flood is certain. Unused dry days get any lake, for example 1.

* Time: **O(n²)** — in the worst case: a search takes O(log n), but removing a day shifts the later ones, which `memmove` does very fast.
* Space: **O(n)** — full lakes and dry days.

## Project layout

| Path | Contents |
|------|----------|
| `src/avoid_flood.h` | Interface, with who frees what |
| `src/avoid_flood.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_avoid_flood.c` | Tests |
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

* [v1-scan-for-a-dry-day](../v1-scan-for-a-dry-day/README.md): Scan for a dry day (`O(n²)` time, `O(n)` space)
