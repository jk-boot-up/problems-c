# 2029. Stone Game IX — v1: Play all games

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/stone-game-ix/)

## Problem

Alice and Bob remove one stone in turn; Alice begins. Whoever makes the sum of all removed stones divisible by 3 loses. If no stones are left, Bob wins. Both play perfectly. Return whether Alice wins.

**Example**
```
[2,1]       → true
[2]         → false
[5,1,2,4,3] → false
```

**Constraints**
* up to `10^5` stones

## Approach: Play all games

> Try every kind of stone for each position and store the winner.

**Memoised game tree.** A position is described by the numbers of stones left for each remainder; the turn and the sum follow from them. A player wins if one safe move leads to a position that this player wins.

* Time: **O(n³)** — one position for each combination of the three counts, three moves each.
* Space: **O(n³)** — the stored winners.

## Project layout

| Path | Contents |
|------|----------|
| `src/stone_game_nine.h` | Interface, with who frees what |
| `src/stone_game_nine.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_stone_game_nine.c` | Tests |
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

* [v2-only-the-remainders-count](../v2-only-the-remainders-count/README.md): Only the remainders count (`O(n)` time, `O(1)` space)
