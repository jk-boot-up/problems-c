# 649. Dota2 Senate — v2: Two queues by turn order

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Queue &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/dota2-senate/)

## Problem

Senators from parties `R` and `D` act in order, round after round. Each active senator bans one opponent from all future rounds. When only
one party has active senators, it wins. Return `"Radiant"` or `"Dire"`.

**Example**
```
"RD" → "Radiant",   "RDD" → "Dire"
```

**Constraints**
* `1 <= n <= 10^4`

## Approach: Two queues by turn order

> Two queues of senator positions; the earlier senator bans the other and goes to the back of the line (index + n).

**Queues of turn indices.** Queue the positions of each party. Compare the fronts: the earlier one bans the other (who is dropped) and
re-enters its queue at `index + n`, i.e. in the next round.

* Time: **O(n)** — each ban removes one senator.
* Space: **O(n)** — the queues.

## Project layout

| Path | Contents |
|------|----------|
| `src/dota2_senate.h` | Interface, with who frees what |
| `src/dota2_senate.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_dota2_senate.c` | Tests |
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

* [v1-strike-out-the-next-opponent](../v1-strike-out-the-next-opponent/README.md): Strike out the next opponent (`O(n²)` time, `O(n)` space)
