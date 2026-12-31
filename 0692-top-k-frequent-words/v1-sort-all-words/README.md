# 692. Top K Frequent Words — v1: Sort all words

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/top-k-frequent-words/)

## Problem

Return the `k` most frequent words, sorted by frequency (highest first); equal frequencies are sorted alphabetically.

**Example**
```
["i","love","leetcode","i","love","coding"], k = 2 → ["i","love"]
["the","day","is","sunny","the","the","the","sunny","is","is"], k = 4 → ["the","is","sunny","day"]
```

**Constraints**
* `1 <= words.length <= 500`; `k` is valid.

## Approach: Sort all words

> Count, then sort the different words by frequency and name.

**Complete sorting.** The comparison function puts higher counts first and orders equal counts alphabetically. This sorts all words, although only `k` are needed.

* Time: **O(n log n)** — all words may be different.
* Space: **O(n)** — counts and the list.

## Project layout

| Path | Contents |
|------|----------|
| `src/top_k_frequent_words.h` | Interface, with who frees what |
| `src/top_k_frequent_words.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_top_k_frequent_words.c` | Tests |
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

* [v2-counting-bounded-heap](../v2-counting-bounded-heap/README.md): Counting + bounded heap (`O(n log k)` time, `O(n)` space)
