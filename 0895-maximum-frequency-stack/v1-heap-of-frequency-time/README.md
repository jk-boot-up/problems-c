# 895. Maximum Frequency Stack — v1: Heap of (frequency, time)

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-frequency-stack/)

## Problem

Design a stack with `push(val)` and `pop()`, which removes and returns the most frequent value; among equally frequent ones, the one closest to the top.

**Example**
```
push 5, 7, 5, 7, 4, 5; pop → 5, pop → 7, pop → 5, pop → 4
```

**Constraints**
* up to `2 * 10^4` calls; `pop` is never called on an empty stack

## Approach: Heap of (frequency, time)

> Order all copies by frequency, then by time of insertion.

**Priority queue.** Every push adds `(copy number, time, value)` to a max-heap. The largest entry is what must be popped.

* Time: **O(log n)** — per call.
* Space: **O(n)** — the heap.

## Project layout

| Path | Contents |
|------|----------|
| `src/freq_stack.h` | Interface, with who frees what |
| `src/freq_stack.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/heap.h` | Binary heap written from scratch |
| `tests/test_freq_stack.c` | Tests |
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

* [v2-a-stack-for-every-frequency](../v2-a-stack-for-every-frequency/README.md): A stack for every frequency (`O(1)` time, `O(n)` space)
