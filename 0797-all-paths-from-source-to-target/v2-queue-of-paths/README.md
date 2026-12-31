# 797. All Paths From Source to Target — v2: Queue of paths

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/all-paths-from-source-to-target/)

## Problem

Given a **DAG** of `n` nodes where `graph[i]` lists the nodes reachable from `i`, return every path from node `0` to node `n - 1`, in any order.

**Example**
```
[[1,2],[3],[3],[]]           → [[0,1,3],[0,2,3]]
[[4,3,1],[3,2,4],[3],[4],[]] → [[0,4],[0,3,4],[0,1,3,4],[0,1,2,3,4],[0,1,4]]
```

**Constraints**
* `2 <= n <= 15`; no cycles.

## Approach: Queue of paths

> Extend all unfinished paths step by step.

**Breadth-first.** The queue contains whole paths. A path at the target is finished; any other one is copied for each following node. The graph has no circles, so every path ends. Short paths are found first, but all unfinished ones are kept in memory.

* Time: **O(2ⁿ · n)** — up to 2ⁿ⁻² paths, each copied in O(n).
* Space: **O(2ⁿ · n)** — the paths in the queue.

## Project layout

| Path | Contents |
|------|----------|
| `src/all_paths_source_target.h` | Interface, with who frees what |
| `src/all_paths_source_target.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_all_paths_source_target.c` | Tests |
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

* [v1-dfs-with-backtracking](../v1-dfs-with-backtracking/README.md): DFS with backtracking (`O(2ⁿ · n)` time, `O(n)` space)
