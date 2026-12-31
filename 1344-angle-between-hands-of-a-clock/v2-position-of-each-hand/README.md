# 1344. Angle Between Hands of a Clock — v2: Position of each hand

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/angle-between-hands-of-a-clock/)

## Problem

Given `hour` (1–12) and `minutes` (0–59), return the smaller angle in degrees between the hour and minute hands.

**Example**
```
hour = 12, minutes = 30 → 165
hour = 3,  minutes = 30 → 75
hour = 3,  minutes = 15 → 7.5
```

**Constraints**
* answers within `10^-5` are accepted

## Approach: Position of each hand

> Compute both angles from 12 o'clock and take the smaller way around.

**Degrees per minute.** The minute hand moves 6° per minute. The hour hand moves 30° per hour plus 0.5° per minute. The difference `d` and `360 - d` are the two angles between the hands; return the smaller one.

* Time: **O(1)** — a few operations.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/clock_angle.h` | Interface, with who frees what |
| `src/clock_angle.c` | Solution |
| `tests/test_clock_angle.c` | Tests |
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

* [v1-move-the-clock-minute-by-minute](../v1-move-the-clock-minute-by-minute/README.md): Move the clock minute by minute (`O(1)` time, `O(1)` space)
