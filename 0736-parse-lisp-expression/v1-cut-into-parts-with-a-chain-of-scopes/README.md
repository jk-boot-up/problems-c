# 736. Parse Lisp Expression — v1: Cut into parts with a chain of scopes

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Recursion &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/parse-lisp-expression/)

## Problem

Evaluate an expression: an integer; a variable (starts with a lowercase letter); `(add e1 e2)`; `(mult e1 e2)`; or `(let v1 e1 v2 e2 … e)`, which assigns the variables one after another and returns `e`. A variable has the value from the innermost scope.

**Example**
```
"(let x 2 (mult x (let x 3 y 4 (add x y))))" → 14
"(let x 3 x 2 x)"                            → 2
"(let x 1 y 2 x (add x y) (add x y))"        → 5
```

**Constraints**
* `1 <= expression.length <= 2000`; all results fit into an `int`

## Approach: Cut into parts with a chain of scopes

> Split each expression into its parts and evaluate them with a scope that knows its parent.

**Closer to the definition.** A scope is a map with a pointer to the outer scope; a lookup goes outwards until the name is found. Nothing has to be removed. But each nested expression is copied and split again on every level.

* Time: **O(n · d)** — `d` is the nesting depth; O(n²) at worst.
* Space: **O(n · d)** — the copied parts on the recursion stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/lisp_expression.h` | Interface, with who frees what |
| `src/lisp_expression.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_lisp_expression.c` | Tests |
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

* [v2-one-stack-of-values-per-variable](../v2-one-stack-of-values-per-variable/README.md): One stack of values per variable (`O(n)` time, `O(n)` space)
