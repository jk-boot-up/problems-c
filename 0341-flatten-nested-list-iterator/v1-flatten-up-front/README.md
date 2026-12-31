# 341. Flatten Nested List Iterator — v1: Flatten up front

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/flatten-nested-list-iterator/)

## Problem

A nested list holds integers or other nested lists. Implement an iterator over all of its integers, in order.

* creating it from a nested list
* `int next()`, `bool hasNext()`

`NestedInteger` (provided in this project) is a struct that tells whether it is a number, and holds the number or the list.

**Example**
```
[[1,1],2,[1,1]] → 1,1,2,1,1
[1,[4,[6]]]     → 1,4,6
[[],[[]]]       → (nothing)
```

**Constraints**
* Up to 500 elements; integers in `[-10^6, 10^6]`

## Approach: Flatten up front

> Recursively copy every integer into a plain list when the iterator is created, then iterate over it.

**Eager flattening.** A recursive walk appends integers to a list; `next` and `hasNext` are an index into it. Simple, but it does all the
work and stores every integer before the first `next`.

* Time: **O(N)** — in the create function, then O(1) per call.
* Space: **O(N)** — the flattened copy.

## Project layout

| Path | Contents |
|------|----------|
| `src/nested_iterator.h` | Interface, with who frees what |
| `src/nested_iterator.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_nested_iterator.c` | Tests |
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

* [v2-lazy-stack-of-iterators](../v2-lazy-stack-of-iterators/README.md): Lazy stack of iterators (`O(1)` time, `O(d)` space)
