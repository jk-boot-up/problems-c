# 729. My Calendar I — v2: Neighbours in a sorted array

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/my-calendar-i/)

## Problem

`book(start, end)` adds the half-open event `[start, end)` and returns true if it overlaps with no earlier booking; otherwise it returns false and adds nothing.

**Example**
```
book(10, 20) → true, book(15, 25) → false, book(20, 30) → true
```

**Constraints**
* `0 <= start < end <= 10^9`, up to `1000` calls

## Approach: Neighbours in a sorted array

> Only the events directly before and after the new one can overlap with it.

**Sorted by start.** An array holds the events in order, and a binary search finds the place of the new one. The event in front of it must have ended by `start`; the next event must not begin before `end`. As booked events never overlap, no other one can be a problem.

* Time: **O(n)** — per booking: the search takes O(log n), but `memmove` shifts the later events, which is very fast.
* Space: **O(n)** — the bookings.

## Project layout

| Path | Contents |
|------|----------|
| `src/my_calendar.h` | Interface, with who frees what |
| `src/my_calendar.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_my_calendar.c` | Tests |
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

* [v1-check-all-bookings](../v1-check-all-bookings/README.md): Check all bookings (`O(n)` time, `O(n)` space)
