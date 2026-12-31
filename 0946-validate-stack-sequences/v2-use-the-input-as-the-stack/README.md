# 946. Validate Stack Sequences — v2: Use the input as the stack

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/validate-stack-sequences/)

## Problem

Given two arrays `pushed` and `popped` with distinct values, return `true` if they could be the result of a sequence of push and pop
operations on an initially empty stack.

**Example**
```
pushed = [1,2,3,4,5], popped = [4,5,3,2,1] → true
pushed = [1,2,3,4,5], popped = [4,3,5,1,2] → false
```

**Constraints**
* `1 <= n <= 1000`; `popped` is a permutation of `pushed`

## Approach: Use the input as the stack

> The finished part of the pushed array has room for the stack.

**In place.** The stack never contains more numbers than were read, so it fits into the front of `pushed`. `size` is the number of entries. The input is overwritten.

* Time: **O(n)** — each number is written and removed at most once.
* Space: **O(1)** — besides the overwritten input.

## Project layout

| Path | Contents |
|------|----------|
| `src/validate_stack_sequences.h` | Interface, with who frees what |
| `src/validate_stack_sequences.c` | Solution |
| `tests/test_validate_stack_sequences.c` | Tests |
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

* [v1-simulate-with-a-stack](../v1-simulate-with-a-stack/README.md): Simulate with a stack (`O(n)` time, `O(n)` space)
