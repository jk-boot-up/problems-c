# 301. Remove Invalid Parentheses — v1: BFS by number of removals

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/remove-invalid-parentheses/)

## Problem

Remove the **minimum** number of parentheses to make the string valid. Return every distinct valid result, in any order. Letters stay.

**Example**
```
"()())()"  → ["(())()","()()()"]
"(a)())()" → ["(a())()","(a)()()"]
")("       → [""]
```

**Constraints**
* `1 <= s.length <= 25`; `s` has letters and parentheses, at most 20 parentheses

## Approach: BFS by number of removals

> Level k of a BFS holds every string with k characters removed; the first level with a valid string is the answer.

**Breadth-first.** Start from `s`. Check every string on the current level; if any are valid, return those. Otherwise build the next level
by deleting one parenthesis from each string, using a `HashMap` so each string is generated once.

* Time: **O(2ⁿ · n)** — in the worst case many subsets are explored, each checked in linear time.
* Space: **O(2ⁿ · n)** — the levels and the visited set.

## Project layout

| Path | Contents |
|------|----------|
| `src/remove_invalid_parentheses.h` | Interface, with who frees what |
| `src/remove_invalid_parentheses.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_remove_invalid_parentheses.c` | Tests |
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

* [v2-dfs-with-counted-removals](../v2-dfs-with-counted-removals/README.md): DFS with counted removals (`O(2ⁿ · n)` time, `O(n²)` space)
