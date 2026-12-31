# 433. Minimum Genetic Mutation — v2: BFS over gene strings

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-genetic-mutation/)

## Problem

A gene is an 8-character string over `A, C, G, T`. A mutation changes one character, and every intermediate gene must be in `bank`.
Return the minimum number of mutations from `startGene` to `endGene`, or `-1` if impossible. `startGene` may not be in the bank.

**Example**
```
Input:  startGene = "AACCGGTT", endGene = "AAACGGTA", bank = ["AACCGGTA","AACCGCTA","AAACGGTA"]
Output: 2
```

**Constraints**
* `0 <= bank.length <= 10`; all strings have length 8.

## Approach: BFS over gene strings

> Genes are nodes; one-letter changes that land in the bank are edges; BFS gives the fewest mutations.

**BFS.** Put the bank in a `HashMap`. From each gene, try all `8 × 3` single-letter changes; any change that is in the bank and not
yet visited joins the next level.

* Time: **O(B·L·4)** — each bank gene is expanded once, trying 4 letters at each of L = 8 positions.
* Space: **O(B)** — the bank set and the queue.

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_genetic_mutation.h` | Interface, with who frees what |
| `src/minimum_genetic_mutation.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_minimum_genetic_mutation.c` | Tests |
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

* [v1-try-all-ways](../v1-try-all-ways/README.md): Try all ways (`O(B! · L)` time, `O(B)` space)
