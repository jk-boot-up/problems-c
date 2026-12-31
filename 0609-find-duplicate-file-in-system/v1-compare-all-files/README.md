# 609. Find Duplicate File in System — v1: Compare all files

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hashmap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-duplicate-file-in-system/)

## Problem

Each entry of `paths` has the form `"dir name1(content1) name2(content2) …"`. Return all groups of at least two files with the same content, as full paths, in any order.

**Example**
```
["root/a 1.txt(abcd) 2.txt(efgh)", "root/c 3.txt(abcd)", "root/c/d 4.txt(efgh)"]
→ [["root/a/2.txt","root/c/d/4.txt"], ["root/a/1.txt","root/c/3.txt"]]
```

**Constraints**
* up to `5 * 10^5` characters in total

## Approach: Compare all files

> Compare each file with all later ones that are not grouped yet.

**Brute force.** Parse all files first. For each file without a group, collect every later file with the same content.

* Time: **O(f² · c)** — `f` files with contents of length `c`.
* Space: **O(n)** — the parsed files.

## Project layout

| Path | Contents |
|------|----------|
| `src/duplicate_files.h` | Interface, with who frees what |
| `src/duplicate_files.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_duplicate_files.c` | Tests |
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

* [v2-group-paths-by-content](../v2-group-paths-by-content/README.md): Group paths by content (`O(n)` time, `O(n)` space)
