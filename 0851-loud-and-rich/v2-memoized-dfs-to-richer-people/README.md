# 851. Loud and Rich — v2: Memoized DFS to richer people

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/loud-and-rich/)

## Problem

`richer[i] = [a, b]` means person `a` has more money than `b`; `quiet[x]` is how loud `x` is (small is quiet, all values differ). For each person `x`, return the quietest person among all who certainly have at least as much money as `x`.

**Example**
```
richer = [[1,0],[2,1],[3,1],[3,7],[4,3],[5,3],[6,3]], quiet = [3,2,5,4,6,1,7,0] → [5,5,2,5,4,5,6,7]
```

**Constraints**
* `1 <= n <= 500`, no contradictions

## Approach: Memoized DFS to richer people

> The quietest among all richer people is the quietest of the answers of those directly above.

**Reuse the answers above.** Draw an edge from each person to those known to be richer. There are no cycles. The answer of `x` is the quietest of `x` itself and the answers of all direct richer people. Store each answer so it is computed only once.

* Time: **O(n + e)** — `e` relations, up to n²/2.
* Space: **O(n + e)** — neighbour lists, answers and recursion.

## Project layout

| Path | Contents |
|------|----------|
| `src/loud_and_rich.h` | Interface, with who frees what |
| `src/loud_and_rich.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_loud_and_rich.c` | Tests |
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

* [v1-topological-order](../v1-topological-order/README.md): Topological order (`O(n + e)` time, `O(n + e)` space)
