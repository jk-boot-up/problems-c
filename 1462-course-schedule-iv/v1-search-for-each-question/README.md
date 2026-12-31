# 1462. Course Schedule IV — v1: Search for each question

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/course-schedule-iv/)

## Problem

There are `numCourses` courses. `prerequisites[i] = [a, b]` means `a` must be taken before `b`. Prerequisites are transitive. For each
query `[u, v]`, return whether `u` is a (direct or indirect) prerequisite of `v`.

**Example**
```
numCourses = 2, prerequisites = [[1,0]], queries = [[0,1],[1,0]] → [false,true]
numCourses = 3, prerequisites = [[1,2],[1,0],[2,0]], queries = [[1,0],[1,2]] → [true,true]
```

**Constraints**
* `2 <= numCourses <= 100`, no cycles, up to `10^4` queries

## Approach: Search for each question

> Look for a way from the first to the second course every time.

**Depth-first search.** Without preparation, equal parts of the graph are searched for many questions again. This is fine if there are only a few.

* Time: **O(q · (n + E))** — one search for each of the `q` questions; `E` can be up to `n²`.
* Space: **O(n + E)** — neighbour lists and marks.

## Project layout

| Path | Contents |
|------|----------|
| `src/course_schedule_iv.h` | Interface, with who frees what |
| `src/course_schedule_iv.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_course_schedule_iv.c` | Tests |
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

* [v2-transitive-closure](../v2-transitive-closure/README.md): Transitive closure (`O(n³ + q)` time, `O(n²)` space)
