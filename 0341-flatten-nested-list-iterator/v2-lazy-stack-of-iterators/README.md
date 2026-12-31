# 341. Flatten Nested List Iterator — v2: Lazy stack of iterators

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

## Approach: Lazy stack of iterators

> Keep a stack of iterators; dive into lists lazily and only stop when an integer is on top.

**Stack of iterators.** Push an iterator over the top-level list. `hasNext` does the real work: while no integer is ready, look at the top
iterator. If it is exhausted, pop it; if its next item is a list, push that list's iterator; if it is an integer, keep it ready. Empty
lists simply get popped. `next` returns the ready integer.

* Time: **O(1)** — amortised: each item and each list is visited once over the whole iteration.
* Space: **O(d)** — one iterator per nesting level.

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

* [v1-flatten-up-front](../v1-flatten-up-front/README.md): Flatten up front (`O(N)` time, `O(N)` space)
