# 735. Asteroid Collision — v1: Search the next collision

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/asteroid-collision/)

## Problem

Each asteroid's size is `|a|` and its direction is its sign (`+` right, `-` left); all move at the same speed. When two meet, the smaller
explodes; equal sizes both explode. Return the asteroids left after all collisions.

**Example**
```
[5,10,-5] → [5,10],   [8,-8] → [],   [10,2,-5] → [10],   [-2,-1,1,2] → [-2,-1,1,2]
```

**Constraints**
* `2 <= n <= 10^4`; `a != 0`

## Approach: Search the next collision

> Find two neighbours that fly towards each other and resolve them, until there are none.

**Simulation on a list.** Only a positive number directly followed by a negative one collides. Remove the smaller one, or both if they are equal, and start the search again.

* Time: **O(n²)** — up to `n` collisions, each with a new search.
* Space: **O(n)** — the list.

## Project layout

| Path | Contents |
|------|----------|
| `src/asteroid_collision.h` | Interface, with who frees what |
| `src/asteroid_collision.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_asteroid_collision.c` | Tests |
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

* [v2-stack-of-survivors](../v2-stack-of-survivors/README.md): Stack of survivors (`O(n)` time, `O(n)` space)
