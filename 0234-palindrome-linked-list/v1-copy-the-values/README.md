# 234. Palindrome Linked List — v1: Copy the values

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/palindrome-linked-list/)

## Problem

Return `true` if a singly linked list reads the same forward and backward.

**Example**
```
1 → 2 → 2 → 1 → true,   1 → 2 → false
```

**Constraints**
* `1 <= n <= 10^5`

**Follow-up:** O(n) time and O(1) space.

## Approach: Copy the values

> Put the values into an array and compare from both ends.

**Two pointers.** A singly linked list cannot be read backwards, but an array can. The list stays unchanged.

* Time: **O(n)** — one copy and half a comparison.
* Space: **O(n)** — the array.

## Project layout

| Path | Contents |
|------|----------|
| `src/palindrome_linked_list.h` | Interface, with who frees what |
| `src/palindrome_linked_list.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_palindrome_linked_list.c` | Tests |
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

* [v2-reverse-second-half](../v2-reverse-second-half/README.md): Reverse second half (`O(n)` time, `O(1)` space)
