# 292. Nim Game — v1: Winning positions step by step

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/nim-game/)

## Problem

There is a heap of `n` stones. Players alternate removing 1, 2 or 3 stones; whoever takes the last stone wins. You move first and both
players play optimally. Return `true` if you can win.

**Example**
```
n = 4 → false
n = 1 → true
n = 5 → true
```

**Constraints**
* `1 <= n <= 2^31 - 1`

## Approach: Winning positions step by step

> A position wins if one of the three moves leads to a losing position.

**Game theory by DP.** With 0 stones left, the player to move has lost. The two positions before that do not exist; they count as won, so that nobody wants to leave them. Compute all positions from small to large. Only the last three positions matter, so three variables are enough. The results show a pattern: every fourth position loses, which leads to the direct formula.

* Time: **O(n)** — one step per position.
* Space: **O(1)** — the last three positions.

## Project layout

| Path | Contents |
|------|----------|
| `src/nim_game.h` | Interface, with who frees what |
| `src/nim_game.c` | Solution |
| `tests/test_nim_game.c` | Tests |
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

* [v2-multiples-of-four-lose](../v2-multiples-of-four-lose/README.md): Multiples of four lose (`O(1)` time, `O(1)` space)
