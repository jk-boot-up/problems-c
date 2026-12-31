# 455. Assign Cookies — v1: Smallest fitting cookie by search

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/assign-cookies/)

## Problem

Child `i` is content with a cookie of size at least `g[i]`. Cookie `j` has size `s[j]`. Each child gets at most one cookie. Return the
maximum number of content children.

**Example**
```
g = [1,2,3], s = [1,1]   → 1
g = [1,2],   s = [1,2,3] → 2
```

**Constraints**
* `1 <= g.length <= 3 * 10^4`, `0 <= s.length <= 3 * 10^4`

## Approach: Smallest fitting cookie by search

> Search for each child the smallest free cookie that is large enough.

**Greedy without sorting.** The order of the children does not matter here. A child takes a cookie that is much too large only if all closer ones are gone already, so another assignment could not serve more children.

* Time: **O(n · m)** — a search over all cookies per child.
* Space: **O(m)** — marks for used cookies.

## Project layout

| Path | Contents |
|------|----------|
| `src/assign_cookies.h` | Interface, with who frees what |
| `src/assign_cookies.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_assign_cookies.c` | Tests |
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

* [v2-sort-and-two-pointers](../v2-sort-and-two-pointers/README.md): Sort and two pointers (`O(n log n + m log m)` time, `O(1)` space)
