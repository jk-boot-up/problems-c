# 726. Number of Atoms — v2: Read from right to left

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-atoms/)

## Problem

Count the atoms in a chemical formula with element names (capital letter plus small letters), numbers and nested parentheses. Return the names in alphabetical order, each followed by its count if it is above 1.

**Example**
```
"H2O"           → "H2O"
"Mg(OH)2"       → "H2MgO2"
"K4(ON(SO3)2)2" → "K4N2O14S4"
```

**Constraints**
* `1 <= formula.length <= 1000`

## Approach: Read from right to left

> Going backwards, the number comes before the element or bracket it belongs to.

**Multiplier stack.** Read from the right. Digits form the next number (1 if there are none). A `)` pushes the current multiplier times this number, a `(` removes it. An element name ends (backwards) with its capital letter; add number times multiplier to its count. At the end, the names are sorted.

* Time: **O(n log n)** — one pass, then sorting the names.
* Space: **O(n)** — stack and counts.

## Project layout

| Path | Contents |
|------|----------|
| `src/number_of_atoms.h` | Interface, with who frees what |
| `src/number_of_atoms.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_number_of_atoms.c` | Tests |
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

* [v1-recursive-descent](../v1-recursive-descent/README.md): Recursive descent (`O(n²)` time, `O(n)` space)
