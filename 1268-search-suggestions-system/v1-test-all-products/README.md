# 1268. Search Suggestions System — v1: Test all products

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/search-suggestions-system/)

## Problem

As each character of `searchWord` is typed, suggest up to three products that start with the typed prefix, in lexicographic order.
Return the list of suggestions after each character.

**Example**
```
products = ["mobile","mouse","moneypot","monitor","mousepad"], searchWord = "mouse"
→ [["mobile","moneypot","monitor"],["mobile","moneypot","monitor"],["mouse","mousepad"],["mouse","mousepad"],["mouse","mousepad"]]
```

**Constraints**
* `1 <= products.length <= 1000`

## Approach: Test all products

> Sort once and scan the whole list for each prefix.

**Linear search.** In the sorted list, the first three products with the prefix are the suggestions. For each typed letter, begin again from the front.

* Time: **O(n log n + L · n)** — sorting and one scan per letter; comparing texts costs their length in addition.
* Space: **O(n)** — a sorted copy.

## Project layout

| Path | Contents |
|------|----------|
| `src/search_suggestions.h` | Interface, with who frees what |
| `src/search_suggestions.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_search_suggestions.c` | Tests |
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

* [v2-sort-binary-search-per-prefix](../v2-sort-binary-search-per-prefix/README.md): Sort + binary search per prefix (`O(n log n + L·(log n + 3))` time, `O(n)` space)
