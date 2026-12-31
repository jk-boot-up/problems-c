# 1366. Rank Teams by Votes — v2: Sort by vote counts

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sorting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/rank-teams-by-votes/)

## Problem

Each vote ranks all teams from best to worst. The team with the most first places wins; ties are broken by second places, and so on; if everything ties, alphabetically. Return the teams in order.

**Example**
```
["ABC","ACB","ABC","ACB","ACB"] → "ACB"
["WXYZ","XYZW"]                 → "XWYZ"
```

**Constraints**
* up to `1000` votes with up to 26 teams

## Approach: Sort by vote counts

> Count for each team how often it was put in each place, and compare teams by these rows.

**One row per team.** `count[t][p]` is how many voters put team `t` in place `p`. A comparison function goes through the places and returns the first difference, larger count first; without a difference the letter decides.

* Time: **O(v · n + n² log n)** — counting `v` votes, then sorting `n` teams with rows of length `n`; with at most 26 teams this is linear in the votes.
* Space: **O(n²)** — the counts, at most 26 × 26.

## Project layout

| Path | Contents |
|------|----------|
| `src/rank_teams.h` | Interface, with who frees what |
| `src/rank_teams.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_rank_teams.c` | Tests |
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

* [v1-stable-sort-from-the-last-place](../v1-stable-sort-from-the-last-place/README.md): Stable sort from the last place (`O(v · n + n³)` time, `O(n²)` space)
