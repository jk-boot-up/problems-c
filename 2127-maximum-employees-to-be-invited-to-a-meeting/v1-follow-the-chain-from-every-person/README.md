# 2127. Maximum Employees to Be Invited to a Meeting — v1: Follow the chain from every person

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Graph General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-employees-to-be-invited-to-a-meeting/)

## Problem

Employee `i` only comes if seated next to `favorite[i]` at one round table. Return the largest number of employees that can be invited.

**Example**
```
[2,2,1,2]   → 3
[1,2,0]     → 3
[3,0,1,4,1] → 4
```

**Constraints**
* `2 <= n <= 10^5`, `favorite[i] != i`

## Approach: Follow the chain from every person

> Walk along the favourites from everybody until someone repeats.

**Simulation of walks.** A walk that returns to its start gives a cycle length. A walk that ends in a mutual pair gives a chain; keep the longest one for each partner. This costs a full walk per person.

* Time: **O(n²)** — `n` walks of up to `n` steps.
* Space: **O(n)** — visit marks and chain lengths.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_invitations.h` | Interface, with who frees what |
| `src/maximum_invitations.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_invitations.c` | Tests |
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

* [v2-long-cycles-or-pairs-with-chains](../v2-long-cycles-or-pairs-with-chains/README.md): Long cycles or pairs with chains (`O(n)` time, `O(n)` space)
