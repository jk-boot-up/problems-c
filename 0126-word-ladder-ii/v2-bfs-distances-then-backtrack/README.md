# 126. Word Ladder II — v2: BFS distances, then backtrack

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/word-ladder-ii/)

## Problem

Return **all** shortest transformation sequences from `beginWord` to `endWord`, changing one letter at a time, where every word after the first must be in `wordList`.

**Example**
```
hit → cog, [hot,dot,dog,lot,log,cog] → [[hit,hot,dot,dog,cog],[hit,hot,lot,log,cog]]
hit → cog, [hot,dot,dog,lot,log]     → []
```

**Constraints**
* word length up to `5`, up to `500` distinct words

## Approach: BFS distances, then backtrack

> BFS records how far each word is from the start; walk back from the end through words exactly one step closer.

**Layers first, paths second.** A BFS from `beginWord` stores the distance of every reachable word. Then a depth-first search starts at `endWord` and only steps to
neighbours whose distance is exactly one less, so every completed path is a shortest one and no dead ends are explored.

* Time: **O(N · L · 26 + P)** — `N` words of length `L`, plus the size `P` of the output.
* Space: **O(N · L)** — distances and the current path.

## Project layout

| Path | Contents |
|------|----------|
| `src/word_ladder_ii.h` | Interface, with who frees what |
| `src/word_ladder_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_word_ladder_ii.c` | Tests |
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

* [v1-bfs-over-whole-paths](../v1-bfs-over-whole-paths/README.md): BFS over whole paths (`O(P · N · L)` time, `O(P · N)` space)
