# 780. Reaching Points — v2: Subtract one step at a time

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reaching-points/)

## Problem

From `(x, y)` you may go to `(x + y, y)` or `(x, x + y)`. Return whether `(tx, ty)` can be reached from `(sx, sy)`.

**Example**
```
(1,1) → (3,5): true
(1,1) → (2,2): false
(1,1) → (1,1): true
```

**Constraints**
* `1 <= sx, sy, tx, ty <= 10^9`

## Approach: Subtract one step at a time

> Go back with single subtractions.

**Undo one addition.** From `(tx, ty)`, subtract the smaller from the larger until the start is reached or passed.

* Time: **O(max(tx, ty))** — for example when one coordinate is 1.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/reaching_points.h` | Interface, with who frees what |
| `src/reaching_points.c` | Solution |
| `tests/test_reaching_points.c` | Tests |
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

* [v1-search-forwards](../v1-search-forwards/README.md): Search forwards (`O(2^(tx + ty))` time, `O(tx + ty)` space)
* [v3-go-backwards-with-modulo](../v3-go-backwards-with-modulo/README.md): Go backwards with modulo (`O(log max(tx, ty))` time, `O(1)` space)
