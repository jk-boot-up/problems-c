# 1797. Design Authentication Manager — v2: Expiry order with a linked queue

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/design-authentication-manager/)

## Problem

Tokens expire `timeToLive` seconds after they are generated or renewed. Implement `generate(id, now)`, `renew(id, now)` (ignored for missing or expired tokens) and
`countUnexpiredTokens(now)`. A token expiring at time `t` is already dead at time `t`. Times strictly increase.

**Example**
```
timeToLive = 5
renew("aaa",1) ignored, generate("aaa",2), count(6) → 1
generate("bbb",7), renew("aaa",8) ignored (expired at 7), renew("bbb",10), count(15) → 0
```

**Constraints**
* up to `2000` calls of each kind

## Approach: Expiry order with a linked queue

> All tokens live equally long, so the order of renewal is the order of expiry: drop dead tokens from the front.

**Queue with stale entries.** Time only moves forward and every token lives equally long, so a queue of `(id, expiry)` in call order is sorted by expiry. A map
holds each token's *current* expiry. Before any action, pop entries from the front that have expired; delete the token only if the popped entry is its
current one (a renewed token has a newer entry further back).

* Time: **O(1)** — amortized: every entry is pushed and popped once.
* Space: **O(n)** — live tokens and stale entries.

## Project layout

| Path | Contents |
|------|----------|
| `src/authentication_manager.h` | Interface, with who frees what |
| `src/authentication_manager.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_authentication_manager.c` | Tests |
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

* [v1-check-every-token-on-count](../v1-check-every-token-on-count/README.md): Check every token on count (`O(n)` time, `O(n)` space)
