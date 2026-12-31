# 149. Max Points on a Line — v2: Slope counting per anchor

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/max-points-on-a-line/)

## Problem

Given an array of distinct `points[i] = [x, y]`, return the maximum number of points that lie on the same straight line.

**Example**
```
[[1,1],[2,2],[3,3]] → 3
[[1,1],[3,2],[5,3],[4,1],[2,3],[1,4]] → 4
```

**Constraints**
* `1 <= points.length <= 300`; `-10^4 <= x, y <= 10^4`; all points are distinct.

## Approach: Slope counting per anchor

> Fix each point and count the others by exact slope (a reduced fraction) in a hash map.

**Exact slopes.** For each anchor point `i`, compute `dx, dy` to every later point, divide both by `gcd(|dx|, |dy|)` and normalize the
sign (so `(1,2)` and `(-1,-2)` match, and vertical lines become `(0,1)`). Count slopes in a `HashMap`; the best line through `i`
has `1 + max count` points. Using fractions avoids floating-point errors.

* Time: **O(n² log C)** — n²/2 pairs, each with a gcd on coordinates up to C.
* Space: **O(n)** — the slope map for one anchor.

## Project layout

| Path | Contents |
|------|----------|
| `src/max_points_on_a_line.h` | Interface, with who frees what |
| `src/max_points_on_a_line.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_max_points_on_a_line.c` | Tests |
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

* [v1-test-every-line](../v1-test-every-line/README.md): Test every line (`O(n³)` time, `O(1)` space)
