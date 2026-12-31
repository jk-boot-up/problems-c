# 811. Subdomain Visit Count — v2: Count every suffix

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/subdomain-visit-count/)

## Problem

Each entry is `"count domain"`. A visit to `discuss.leetcode.com` also counts for `leetcode.com` and `com`. Return the total counts of all domains in the same format, in any order.

**Example**
```
["9001 discuss.leetcode.com"] → ["9001 discuss.leetcode.com","9001 leetcode.com","9001 com"]
```

**Constraints**
* up to `100` entries with two or three parts

## Approach: Count every suffix

> A visit counts for the domain itself and for each part after a dot.

**Hash map from domain to count.** Read the number, then cut off the first part of the domain again and again until no dot is left. Add the number for each remaining text.

* Time: **O(L)** — total length of all entries; a domain has at most three parts.
* Space: **O(L)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/subdomain_visits.h` | Interface, with who frees what |
| `src/subdomain_visits.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_subdomain_visits.c` | Tests |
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

* [v1-trie-from-right-to-left](../v1-trie-from-right-to-left/README.md): Trie from right to left (`O(L · b)` time, `O(L)` space)
