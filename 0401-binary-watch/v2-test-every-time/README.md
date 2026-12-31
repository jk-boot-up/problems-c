# 401. Binary Watch — v2: Test every time

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-watch/)

## Problem

A binary watch shows the hour (0–11) with 4 lamps and the minute (0–59) with 6 lamps. Return all times with exactly `turnedOn` lamps on, in any order. The hour has no leading zero, the minute always two digits.

**Example**
```
turnedOn = 1 → ["0:01","0:02","0:04","0:08","0:16","0:32","1:00","2:00","4:00","8:00"]
turnedOn = 9 → []
```

**Constraints**
* `0 <= turnedOn <= 10`

## Approach: Test every time

> There are only 720 times; count the bits of hour and minute for each one.

**Turn the question around.** Instead of choosing lamps and checking whether they show a valid time, go through all valid times and count their lamps with `__builtin_popcount`.

* Time: **O(1)** — always 720 times.
* Space: **O(1)** — besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/binary_watch.h` | Interface, with who frees what |
| `src/binary_watch.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_binary_watch.c` | Tests |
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

* [v1-choose-the-lamps](../v1-choose-the-lamps/README.md): Choose the lamps (`O(1)` time, `O(1)` space)
