# 1948. Delete Duplicate Folders in System — v2: Number the shapes

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Trie &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/delete-duplicate-folders-in-system/)

## Problem

Each path is a list of folder names from the root. Two folders are identical if they contain the same non-empty set of identical subfolders (their own names do not matter). All identical folders are marked together with their subfolders and then deleted once. Return the remaining paths in any order.

**Example**
```
[[a],[c],[d],[a,b],[c,b],[d,a]] → [[d],[d,a]]
[[a,b],[c,d],[c],[a]]           → all four paths
```

**Constraints**
* up to `2 * 10^4` paths, each parent folder is also given

## Approach: Number the shapes

> Equal subtrees get the same number, so folders are compared by a single integer.

**Bottom up.** Build a tree of folders with sorted children. The shape of a folder is described by the names of its children together with their shape numbers. A map gives equal descriptions the same number. Empty folders have shape 0 and never count as duplicates. Afterwards, walk from the root and skip all folders whose shape occurs more than once.

* Time: **O(L log L)** — `L` is the total length of all paths; sorting the paths puts the children in order.
* Space: **O(L)** — tree and descriptions; numbers keep these short.

## Project layout

| Path | Contents |
|------|----------|
| `src/duplicate_folders.h` | Interface, with who frees what |
| `src/duplicate_folders.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_duplicate_folders.c` | Tests |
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

* [v1-write-out-whole-subtrees](../v1-write-out-whole-subtrees/README.md): Write out whole subtrees (`O(L²)` time, `O(L²)` space)
