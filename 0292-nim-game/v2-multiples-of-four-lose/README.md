# 292. Nim Game — v2: Multiples of four lose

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

## Approach: Multiples of four lose

> Multiples of 4 are losing positions: whatever you take, your opponent can make the total 4.

**Pattern.** With 1–3 stones you take them all. With 4, every move leaves 1–3 for your opponent. In general, if `n % 4 != 0` take
`n % 4` stones to leave a multiple of 4; from a multiple of 4, whatever `k` you take, the opponent takes `4 - k`.

* Time: **O(1)** — one division with remainder.
* Space: **O(1)**.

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

* [v1-winning-positions-step-by-step](../v1-winning-positions-step-by-step/README.md): Winning positions step by step (`O(n)` time, `O(1)` space)
