# 155. Min Stack — v2: Value-and-minimum pairs

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/min-stack/)

## Problem

Design a stack that supports `push(val)`, `pop()`, `top()` and `getMin()` (the smallest element in the stack), each in **O(1)** time.
`pop`, `top` and `getMin` are only called on a non-empty stack.

**Example**
```
push(-2), push(0), push(-3)
getMin() → -3
pop()
top()    → 0
getMin() → -2
```

**Constraints**
* `-2^31 <= val <= 2^31 - 1`; at most `3 * 10^4` calls.

## Approach: Value-and-minimum pairs

> Store, with every pushed value, the minimum of the stack at that moment.

**Pairs.** Each stack entry is `(value, minSoFar)` where `minSoFar = min(value, previous top's minSoFar)`. Popping restores the previous
minimum automatically, because it is stored in the entry below.

* Time: **O(1)** — every operation touches only the top.
* Space: **O(n)** — two numbers per element.

## Project layout

| Path | Contents |
|------|----------|
| `src/min_stack.h` | Interface, with who frees what |
| `src/min_stack.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_min_stack.c` | Tests |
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

* [v1-search-the-minimum](../v1-search-the-minimum/README.md): Search the minimum (`O(n)` time, `O(n)` space)
