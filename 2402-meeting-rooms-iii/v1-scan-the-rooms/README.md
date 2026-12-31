# 2402. Meeting Rooms III — v1: Scan the rooms

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/meeting-rooms-iii/)

## Problem

There are `n` rooms. Meetings `[start, end)` are served in order of start: each takes the lowest-numbered free room, or, if all are busy, waits for the first room to become free
and keeps its duration. Return the room that hosted the most meetings (lowest number on ties).

**Example**
```
n = 2, [[0,10],[1,5],[2,7],[3,4]]         → 0
n = 3, [[1,20],[2,10],[3,5],[4,9],[6,8]]  → 1
```

**Constraints**
* `1 <= n <= 100`, up to `10^5` meetings, start times are distinct

## Approach: Scan the rooms

> Store when each room becomes free and check all rooms for every meeting.

**Direct simulation.** `freeAt[r]` is the end of the last meeting in room `r`. For each meeting look for the first room with `freeAt <= start`; if there is none, use the one with the
smallest `freeAt`.

* Time: **O(m log m + m · n)** — a scan of all rooms per meeting.
* Space: **O(n + m)** — the free times and the sorted copy.

## Project layout

| Path | Contents |
|------|----------|
| `src/meeting_rooms_iii.h` | Interface, with who frees what |
| `src/meeting_rooms_iii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_meeting_rooms_iii.c` | Tests |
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

* [v2-two-heaps-free-and-busy-rooms](../v2-two-heaps-free-and-busy-rooms/README.md): Two heaps: free and busy rooms (`O(m log m + m log n)` time, `O(n + m)` space)
