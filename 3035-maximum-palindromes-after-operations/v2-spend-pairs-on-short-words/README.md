# 3035. Maximum Palindromes After Operations — v2: Spend pairs on short words

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-palindromes-after-operations/)

## Problem

You may swap any two characters, also between different `words`, any number of times. Return the largest number of words that can be palindromes at the same time.

**Example**
```
["abbb","ba","aa"] → 3
["abc","ab"]       → 2
["cd","ef","a"]    → 1
```

**Constraints**
* `1 <= words.length <= 1000`, `1 <= words[i].length <= 100`

## Approach: Spend pairs on short words

> Letters can move anywhere, so only the number of equal pairs and the word lengths matter.

**Pairs are the resource.** A palindrome of length `L` needs `L / 2` pairs of equal letters; a middle letter can be anything left over. Count the pairs in all words together and serve the shortest words first.

* Time: **O(C + n log n)** — `C` characters, then sorting the lengths.
* Space: **O(n)** — the lengths.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_palindromes.h` | Interface, with who frees what |
| `src/maximum_palindromes.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_palindromes.c` | Tests |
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

* [v1-choose-words-with-a-knapsack](../v1-choose-words-with-a-knapsack/README.md): Choose words with a knapsack (`O(n · C)` time, `O(C)` space)
