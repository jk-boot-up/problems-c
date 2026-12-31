# 355. Design Twitter — v2: Hash maps + k-way merge

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/design-twitter/)

## Problem

Design a simplified Twitter:
* `postTweet(userId, tweetId)`;
* `getNewsFeed(userId)`: the 10 most recent tweet ids posted by the user or anyone they follow, newest first;
* `follow(followerId, followeeId)` and `unfollow(followerId, followeeId)`.

**Example**
```
postTweet(1,5); getNewsFeed(1) → [5]; follow(1,2); postTweet(2,6);
getNewsFeed(1) → [6,5]; unfollow(1,2); getNewsFeed(1) → [5]
```

**Constraints**
* At most `3 * 10^4` calls.

## Approach: Hash maps + k-way merge

> Each user's tweets are a newest-first list; a news feed merges the lists of the user and their followees with a heap.

**Own hash map.** It leads from a user id to the tweets of the user (stored with a global timestamp) and the set of followed users.
`getNewsFeed` pushes the newest tweet of each relevant user into a max-heap by time, then pops up to 10 times, each time pushing that user's
next-older tweet.

* Time: **O(F log F)** — per feed, where F is the number of followees (posting and following are O(1)).
* Space: **O(T + E)** — all tweets and follow links.

## Project layout

| Path | Contents |
|------|----------|
| `src/twitter.h` | Interface, with who frees what |
| `src/twitter.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/heap.h` | Binary heap written from scratch |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_twitter.c` | Tests |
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

* [v1-one-list-of-all-posts](../v1-one-list-of-all-posts/README.md): One list of all posts (`O(T)` time, `O(T + E)` space)
