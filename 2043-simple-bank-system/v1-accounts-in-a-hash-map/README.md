# 2043. Simple Bank System — v1: Accounts in a hash map

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/simple-bank-system/)

## Problem

A bank has accounts `1..n` with starting balances. `transfer(a, b, money)`, `deposit(a, money)` and `withdraw(a, money)` return whether the transaction is
valid (the accounts exist and the paying account has enough) and apply it only if it is.

**Example**
```
balance = [10,100,20,50,30]
withdraw(3,10) → true, transfer(5,1,20) → true, deposit(5,20) → true
transfer(3,4,15) → false (only 10 left), withdraw(10,50) → false (no such account)
```

**Constraints**
* `1 <= n <= 10^5`, `0 <= balance[i], money <= 10^12`

## Approach: Accounts in a hash map

> Look up each account by its number.

**Independent of the numbering.** The map connects each account number to its balance, and a failed lookup replaces the range check. This also works if the numbers have gaps, but it needs more memory and time than an array.

* Time: **O(1)** — per transaction, on average.
* Space: **O(n)** — one entry per account.

## Project layout

| Path | Contents |
|------|----------|
| `src/simple_bank_system.h` | Interface, with who frees what |
| `src/simple_bank_system.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_simple_bank_system.c` | Tests |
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

* [v2-validate-then-apply](../v2-validate-then-apply/README.md): Validate, then apply (`O(1)` time, `O(n)` space)
