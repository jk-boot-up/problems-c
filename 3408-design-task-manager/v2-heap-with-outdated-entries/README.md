# 3408. Design Task Manager — v2: Heap with outdated entries

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/design-task-manager/)

## Problem

Tasks are `[userId, taskId, priority]`. Support `add(userId, taskId, priority)`, `edit(taskId, newPriority)`, `rmv(taskId)` and `execTop()`, which removes the task with the highest priority (for ties, the highest `taskId`) and returns its user, or -1 if there is none.

**Example**
```
tasks = [[1,101,10],[2,102,20],[3,103,15]]
add(4,104,5), edit(102,8), execTop() → 3, rmv(101), add(5,105,15), execTop() → 5
```

**Constraints**
* up to `10^5` tasks and `2 * 10^5` calls

## Approach: Heap with outdated entries

> Changes add a new entry; old ones are recognized and skipped at the top.

**Lazy deletion.** A map holds the current user and priority of each task. `edit` updates the map and adds a new heap entry; `rmv` only deletes from the map. `execTop` removes entries until one agrees with the map.

* Time: **O(log n)** — amortized per call; every entry is removed once.
* Space: **O(n + c)** — tasks and up to one entry per change.

## Project layout

| Path | Contents |
|------|----------|
| `src/task_manager.h` | Interface, with who frees what |
| `src/task_manager.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/heap.h` | Binary heap written from scratch |
| `tests/test_task_manager.c` | Tests |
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

* [v1-sorted-array](../v1-sorted-array/README.md): Sorted array (`O(n)` time, `O(n)` space)
