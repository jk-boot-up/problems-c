# 495. Teemo Attacking — v1: Merge intervals

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/teemo-attacking/)

## Problem

An attack at second `t` poisons during `[t, t + duration - 1]`; a new attack restarts the timer. `timeSeries` is sorted. Return the total number of poisoned seconds.

**Example**
```
[1,4], duration = 2 → 4
[1,2], duration = 2 → 3
```

**Constraints**
* `1 <= timeSeries.length <= 10^4`, values up to `10^7`

## Approach: Merge intervals

> Keep the end of the current poisoning and count only new seconds.

**Interval view.** An attack adds the seconds from `max(end, t)` to `t + duration`. This also works when durations differ between attacks.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/poisoned_duration.h` | Interface, with who frees what |
| `src/poisoned_duration.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_poisoned_duration.c` | Tests |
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

* [v2-add-the-time-until-the-next-attack](../v2-add-the-time-until-the-next-attack/README.md): Add the time until the next attack (`O(n)` time, `O(1)` space)
