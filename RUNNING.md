# How to run the C projects, step by step

This collection has 1,100 problems and 2,266 projects: one for every version (v1, v2, …) of a problem.
All of them are run in the same way, so the steps below work for each one. The [last section](#every-project-and-version)
lists the exact command for every project and version.

This guide exists as [HTML](RUNNING.html), [PDF](RUNNING.pdf) and [Markdown](RUNNING.md).

## 1. Install the tools

You need `make` and a C11 compiler (GCC or Clang). Running several projects at once also needs Python 3.
The animations need only a web browser.
All projects were tested on macOS with Clang and on Ubuntu 24.04 with GCC.

**macOS**

```bash
xcode-select --install
```

**Ubuntu or Debian**

```bash
sudo apt update
sudo apt install build-essential git python3
```

**Windows**

Use WSL (Windows Subsystem for Linux). Run this in PowerShell as administrator, restart if asked, then open Ubuntu and
follow the Ubuntu steps. The projects are not made for the Microsoft compiler. WSL itself was not tested.

```powershell
wsl --install
```

Check that everything is there:

```bash
cc --version
make --version
python3 --version
```

## 2. Get the code

```bash
git clone https://github.com/jk-boot-up/problems-c.git
cd problems-c
```

## 3. Find a project

Every problem has a folder with its four-digit LeetCode number, and every version has a folder inside it:

```
0001-two-sum/
├── v1-brute-force/          version 1: the simplest approach
└── v2-one-pass-hash-map/    version 2: a more efficient approach
```

Open `index.html` in a browser to search by number, title, topic or approach. To list the versions of one problem in the
terminal:

```bash
ls -d 0001-*/v*
```

## 4. Run one version

1. Go to the folder of the version:

```bash
cd 0001-two-sum/v2-one-pass-hash-map
```

2. Build it and run its tests:

```bash
make test
```

3. Read the result. First come the build and run commands, then one line for each test:

```
./build/test_two_sum
PASS example1
PASS example2
PASS duplicates
```

`PASS` means that the test succeeded. After `FAIL`, the lines above it show the file, the line and the wrong value.

4. Remove the build files when you are done, and go back:

```bash
make clean
cd ../..
```

To run another version, use its folder in step 1. The projects are solutions with tests, not programs that ask for input;
step 6 shows how to call one with your own values.

## 5. Watch the animation

Open `animation/index.html` of the version in a browser. No server or internet connection is needed.

```bash
open 0001-two-sum/v2-one-pass-hash-map/animation/index.html        # macOS
xdg-open 0001-two-sum/v2-one-pass-hash-map/animation/index.html    # Linux
```

1. Choose the **Walkthrough** tab.
2. Pick a scenario.
3. Press **Play**, or use the arrow keys to go step by step.
4. Turn the voice on or off with the **Narration** button or the `N` key.

## 6. Run a solution with your own input

1. Look at the header in `src/`. It declares the functions and says who frees the result.
2. Go to the folder of the version, and write a small program there, for example `try.c`:

```c
#include <stdio.h>
#include "two_sum.h"

int main(void) {
    int nums[] = {4, 9, 3, 6}, out[2];
    two_sum(nums, 4, 10, out);
    printf("%d %d\n", out[0], out[1]);
    return 0;
}
```

3. Build it together with the solution, and run it. It prints `0 3`, because 4 + 6 = 10.

```bash
cc -std=c11 -D_XOPEN_SOURCE=700 -Isrc src/*.c try.c -lm -o try
./try
```

Keep your own files outside the project folders if you use `tools/generate.py`: it deletes and recreates them.

## 7. Run many projects at once

Run these commands in the main folder of the collection:

```bash
make test P=1        # every version of problem 1
make test            # the shared helpers and all projects
make test JOBS=4     # the same with 4 projects at a time
make clean           # remove all build files
```

Only failures are shown in full; the last line counts the projects that pass. All projects together took about 18 minutes
on a Mac, partly because macOS checks every new program when it starts for the first time.

## 8. If something goes wrong

| Message or problem | What to do |
|--------------------|------------|
| `cc: command not found` or `make: command not found` | Install the tools from step 1 |
| `No rule to make target 'test'` | You are not in the folder of a version; see step 4 |
| The compiler does not know `-fsanitize` | Run `make clean`, then `make test SANITIZE=` to build without the sanitizers |
| `heap block(s) leaked` | The code did not free memory that it had allocated |
| The animation has no sound | Press **Play** once, check the **Narration** button, and try another browser |
| You want to use another compiler | Run `make clean`, then `make test CC=gcc` or `make test CC=clang` |

To look into a failing test with a debugger, build it with `make test`, then start `lldb build/test_two_sum` (macOS) or
`gdb build/test_two_sum` (Linux).

## Every project and version

Run each command in the main folder of the collection. The brackets keep your terminal in that folder.

**1. Two Sum**

```bash
(cd 0001-two-sum/v1-brute-force && make test)
(cd 0001-two-sum/v2-one-pass-hash-map && make test)
```

**2. Add Two Numbers**

```bash
(cd 0002-add-two-numbers/v1-convert-to-large-integers && make test)
(cd 0002-add-two-numbers/v2-digit-by-digit-with-carry && make test)
```

**3. Longest Substring Without Repeating Characters**

```bash
(cd 0003-longest-substring-without-repeating-characters/v1-window-with-a-hash-set && make test)
(cd 0003-longest-substring-without-repeating-characters/v2-window-with-last-seen-index && make test)
```

**4. Median of Two Sorted Arrays**

```bash
(cd 0004-median-of-two-sorted-arrays/v1-merge-until-the-middle && make test)
(cd 0004-median-of-two-sorted-arrays/v2-binary-search-on-the-partition && make test)
```

**5. Longest Palindromic Substring**

```bash
(cd 0005-longest-palindromic-substring/v1-dp-table && make test)
(cd 0005-longest-palindromic-substring/v2-expand-around-centre && make test)
```

**6. Zigzag Conversion**

```bash
(cd 0006-zigzag-conversion/v1-fill-a-real-grid && make test)
(cd 0006-zigzag-conversion/v2-row-simulation && make test)
```

**7. Reverse Integer**

```bash
(cd 0007-reverse-integer/v1-reverse-the-text && make test)
(cd 0007-reverse-integer/v2-digit-popping-with-overflow-check && make test)
```

**8. String to Integer (atoi)**

```bash
(cd 0008-string-to-integer-atoi/v1-single-pass-with-clamping && make test)
(cd 0008-string-to-integer-atoi/v2-state-machine && make test)
```

**9. Palindrome Number**

```bash
(cd 0009-palindrome-number/v1-compare-as-a-string && make test)
(cd 0009-palindrome-number/v2-reverse-half-the-digits && make test)
```

**10. Regular Expression Matching**

```bash
(cd 0010-regular-expression-matching/v1-recursion && make test)
(cd 0010-regular-expression-matching/v2-bottom-up-dp && make test)
```

**11. Container With Most Water**

```bash
(cd 0011-container-with-most-water/v1-brute-force && make test)
(cd 0011-container-with-most-water/v2-two-pointers && make test)
```

**12. Integer to Roman**

```bash
(cd 0012-integer-to-roman/v1-one-table-per-decimal-place && make test)
(cd 0012-integer-to-roman/v2-greedy-value-table && make test)
```

**13. Roman to Integer**

```bash
(cd 0013-roman-to-integer/v1-add-everything-then-correct && make test)
(cd 0013-roman-to-integer/v2-look-one-ahead && make test)
```

**14. Longest Common Prefix**

```bash
(cd 0014-longest-common-prefix/v1-compare-the-two-extremes && make test)
(cd 0014-longest-common-prefix/v2-vertical-scan && make test)
```

**15. 3Sum**

```bash
(cd 0015-3sum/v1-hash-set-per-fixed-number && make test)
(cd 0015-3sum/v2-sort-two-pointers && make test)
```

**16. 3Sum Closest**

```bash
(cd 0016-3sum-closest/v1-test-all-triples && make test)
(cd 0016-3sum-closest/v2-sort-two-pointers && make test)
```

**17. Letter Combinations of a Phone Number**

```bash
(cd 0017-letter-combinations-of-a-phone-number/v1-iterative-expansion && make test)
(cd 0017-letter-combinations-of-a-phone-number/v2-backtracking && make test)
```

**18. 4Sum**

```bash
(cd 0018-4sum/v1-four-loops-and-a-set && make test)
(cd 0018-4sum/v2-sort-two-loops-two-pointers && make test)
```

**19. Remove Nth Node From End of List**

```bash
(cd 0019-remove-nth-node-from-end-of-list/v1-count-length-then-remove && make test)
(cd 0019-remove-nth-node-from-end-of-list/v2-one-pass-gap-of-n && make test)
```

**20. Valid Parentheses**

```bash
(cd 0020-valid-parentheses/v1-remove-inner-pairs && make test)
(cd 0020-valid-parentheses/v2-stack-of-openers && make test)
```

**21. Merge Two Sorted Lists**

```bash
(cd 0021-merge-two-sorted-lists/v1-recursive && make test)
(cd 0021-merge-two-sorted-lists/v2-iterative-with-dummy-head && make test)
```

**22. Generate Parentheses**

```bash
(cd 0022-generate-parentheses/v1-generate-everything-and-test && make test)
(cd 0022-generate-parentheses/v2-backtracking-with-open-close-counts && make test)
```

**23. Merge k Sorted Lists**

```bash
(cd 0023-merge-k-sorted-lists/v1-min-heap-of-list-heads && make test)
(cd 0023-merge-k-sorted-lists/v2-pairwise-divide-and-conquer && make test)
```

**24. Swap Nodes in Pairs**

```bash
(cd 0024-swap-nodes-in-pairs/v1-recursion && make test)
(cd 0024-swap-nodes-in-pairs/v2-iterative-re-linking && make test)
```

**25. Reverse Nodes in k-Group**

```bash
(cd 0025-reverse-nodes-in-k-group/v1-nodes-in-an-array && make test)
(cd 0025-reverse-nodes-in-k-group/v2-iterative-group-reversal && make test)
```

**26. Remove Duplicates from Sorted Array**

```bash
(cd 0026-remove-duplicates-from-sorted-array/v1-sorted-set && make test)
(cd 0026-remove-duplicates-from-sorted-array/v2-two-pointers && make test)
```

**27. Remove Element**

```bash
(cd 0027-remove-element/v1-shift-the-rest && make test)
(cd 0027-remove-element/v2-read-write-pointers && make test)
```

**28. Find the Index of the First Occurrence in a String**

```bash
(cd 0028-find-the-index-of-the-first-occurrence-in-a-string/v1-brute-force && make test)
(cd 0028-find-the-index-of-the-first-occurrence-in-a-string/v2-kmp && make test)
```

**29. Divide Two Integers**

```bash
(cd 0029-divide-two-integers/v1-exponential-subtraction && make test)
(cd 0029-divide-two-integers/v2-long-division-in-base-2 && make test)
```

**30. Substring with Concatenation of All Words**

```bash
(cd 0030-substring-with-concatenation-of-all-words/v1-check-every-start && make test)
(cd 0030-substring-with-concatenation-of-all-words/v2-word-step-sliding-window && make test)
```

**31. Next Permutation**

```bash
(cd 0031-next-permutation/v1-search-the-last-possible-improvement && make test)
(cd 0031-next-permutation/v2-pivot-swap-reverse && make test)
```

**32. Longest Valid Parentheses**

```bash
(cd 0032-longest-valid-parentheses/v1-index-stack-with-sentinel && make test)
(cd 0032-longest-valid-parentheses/v2-two-passes-with-counters && make test)
```

**33. Search in Rotated Sorted Array**

```bash
(cd 0033-search-in-rotated-sorted-array/v1-find-the-rotation-first && make test)
(cd 0033-search-in-rotated-sorted-array/v2-binary-search-on-the-sorted-half && make test)
```

**34. Find First and Last Position of Element in Sorted Array**

```bash
(cd 0034-find-first-and-last-position-of-element-in-sorted-array/v1-one-pass && make test)
(cd 0034-find-first-and-last-position-of-element-in-sorted-array/v2-two-lower-bounds && make test)
```

**35. Search Insert Position**

```bash
(cd 0035-search-insert-position/v1-linear-search && make test)
(cd 0035-search-insert-position/v2-lower-bound-binary-search && make test)
```

**36. Valid Sudoku**

```bash
(cd 0036-valid-sudoku/v1-three-separate-checks && make test)
(cd 0036-valid-sudoku/v2-seen-sets-in-one-pass && make test)
```

**37. Sudoku Solver**

```bash
(cd 0037-sudoku-solver/v1-try-the-next-empty-cell && make test)
(cd 0037-sudoku-solver/v2-backtracking-with-bitmasks && make test)
```

**38. Count and Say**

```bash
(cd 0038-count-and-say/v1-recursion-and-strspn && make test)
(cd 0038-count-and-say/v2-run-length-encoding && make test)
```

**39. Combination Sum**

```bash
(cd 0039-combination-sum/v1-build-up-by-sums && make test)
(cd 0039-combination-sum/v2-sorted-backtracking && make test)
```

**40. Combination Sum II**

```bash
(cd 0040-combination-sum-ii/v1-all-selections-and-a-set && make test)
(cd 0040-combination-sum-ii/v2-sorted-backtracking-with-skips && make test)
```

**41. First Missing Positive**

```bash
(cd 0041-first-missing-positive/v1-hash-set && make test)
(cd 0041-first-missing-positive/v2-cyclic-placement && make test)
```

**42. Trapping Rain Water**

```bash
(cd 0042-trapping-rain-water/v1-prefix-suffix-maximum-arrays && make test)
(cd 0042-trapping-rain-water/v2-two-pointers && make test)
```

**43. Multiply Strings**

```bash
(cd 0043-multiply-strings/v1-add-shifted-partial-products && make test)
(cd 0043-multiply-strings/v2-grade-school-multiplication && make test)
```

**44. Wildcard Matching**

```bash
(cd 0044-wildcard-matching/v1-dp-table && make test)
(cd 0044-wildcard-matching/v2-greedy-with-star-backtracking && make test)
```

**45. Jump Game II**

```bash
(cd 0045-jump-game-ii/v1-dynamic-programming && make test)
(cd 0045-jump-game-ii/v2-greedy-windows && make test)
```

**46. Permutations**

```bash
(cd 0046-permutations/v1-path-with-used-flags && make test)
(cd 0046-permutations/v2-in-place-swapping && make test)
```

**47. Permutations II**

```bash
(cd 0047-permutations-ii/v1-sorted-backtracking-with-used-flags && make test)
(cd 0047-permutations-ii/v2-next-permutation && make test)
```

**48. Rotate Image**

```bash
(cd 0048-rotate-image/v1-copy-into-a-new-matrix && make test)
(cd 0048-rotate-image/v2-transpose-reverse-rows && make test)
```

**49. Group Anagrams**

```bash
(cd 0049-group-anagrams/v1-sorted-word-key && make test)
(cd 0049-group-anagrams/v2-letter-count-key && make test)
```

**50. Pow(x, n)**

```bash
(cd 0050-powx-n/v1-recursive-fast-power && make test)
(cd 0050-powx-n/v2-iterative-binary-exponentiation && make test)
```

**51. N-Queens**

```bash
(cd 0051-n-queens/v1-test-all-orders-of-columns && make test)
(cd 0051-n-queens/v2-backtracking-with-attack-sets && make test)
```

**52. N-Queens II**

```bash
(cd 0052-n-queens-ii/v1-boolean-arrays && make test)
(cd 0052-n-queens-ii/v2-bitmask-backtracking && make test)
```

**53. Maximum Subarray**

```bash
(cd 0053-maximum-subarray/v1-brute-force-over-all-starts && make test)
(cd 0053-maximum-subarray/v2-kadane-s-algorithm && make test)
```

**54. Spiral Matrix**

```bash
(cd 0054-spiral-matrix/v1-walk-and-turn-at-obstacles && make test)
(cd 0054-spiral-matrix/v2-shrinking-boundaries && make test)
```

**55. Jump Game**

```bash
(cd 0055-jump-game/v1-mark-all-reachable-places && make test)
(cd 0055-jump-game/v2-greedy-reach && make test)
```

**56. Merge Intervals**

```bash
(cd 0056-merge-intervals/v1-insert-one-after-the-other && make test)
(cd 0056-merge-intervals/v2-sort-then-sweep && make test)
```

**57. Insert Interval**

```bash
(cd 0057-insert-interval/v1-append-sort-and-merge && make test)
(cd 0057-insert-interval/v2-three-phase-linear-scan && make test)
```

**58. Length of Last Word**

```bash
(cd 0058-length-of-last-word/v1-split-into-words && make test)
(cd 0058-length-of-last-word/v2-backward-scan && make test)
```

**59. Spiral Matrix II**

```bash
(cd 0059-spiral-matrix-ii/v1-turn-at-obstacles && make test)
(cd 0059-spiral-matrix-ii/v2-shrinking-boundaries && make test)
```

**60. Permutation Sequence**

```bash
(cd 0060-permutation-sequence/v1-step-from-one-order-to-the-next && make test)
(cd 0060-permutation-sequence/v2-factorial-number-system && make test)
```

**61. Rotate List**

```bash
(cd 0061-rotate-list/v1-one-step-at-a-time && make test)
(cd 0061-rotate-list/v2-ring-and-cut && make test)
```

**62. Unique Paths**

```bash
(cd 0062-unique-paths/v1-combinatorics && make test)
(cd 0062-unique-paths/v2-one-rolling-row && make test)
```

**63. Unique Paths II**

```bash
(cd 0063-unique-paths-ii/v1-recursion && make test)
(cd 0063-unique-paths-ii/v2-one-rolling-row && make test)
```

**64. Minimum Path Sum**

```bash
(cd 0064-minimum-path-sum/v1-full-dp-table && make test)
(cd 0064-minimum-path-sum/v2-one-rolling-row && make test)
```

**65. Valid Number**

```bash
(cd 0065-valid-number/v1-single-scan-with-flags && make test)
(cd 0065-valid-number/v2-state-machine && make test)
```

**66. Plus One**

```bash
(cd 0066-plus-one/v1-convert-to-a-large-integer && make test)
(cd 0066-plus-one/v2-carry-from-the-right && make test)
```

**67. Add Binary**

```bash
(cd 0067-add-binary/v1-large-integers && make test)
(cd 0067-add-binary/v2-right-to-left-with-carry && make test)
```

**68. Text Justification**

```bash
(cd 0068-text-justification/v1-hand-out-spaces-one-by-one && make test)
(cd 0068-text-justification/v2-greedy-line-packing && make test)
```

**69. Sqrt(x)**

```bash
(cd 0069-sqrtx/v1-binary-search && make test)
(cd 0069-sqrtx/v2-newton-s-method && make test)
```

**70. Climbing Stairs**

```bash
(cd 0070-climbing-stairs/v1-memoized-recursion && make test)
(cd 0070-climbing-stairs/v2-two-rolling-variables && make test)
```

**71. Simplify Path**

```bash
(cd 0071-simplify-path/v1-from-the-right && make test)
(cd 0071-simplify-path/v2-stack-of-directories && make test)
```

**72. Edit Distance**

```bash
(cd 0072-edit-distance/v1-recursion && make test)
(cd 0072-edit-distance/v2-2d-dp-table && make test)
```

**73. Set Matrix Zeroes**

```bash
(cd 0073-set-matrix-zeroes/v1-row-and-column-sets && make test)
(cd 0073-set-matrix-zeroes/v2-markers-in-row-column-0 && make test)
```

**74. Search a 2D Matrix**

```bash
(cd 0074-search-a-2d-matrix/v1-staircase-from-the-corner && make test)
(cd 0074-search-a-2d-matrix/v2-binary-search-on-the-flattened-index && make test)
```

**75. Sort Colors**

```bash
(cd 0075-sort-colors/v1-count-the-colors && make test)
(cd 0075-sort-colors/v2-dutch-national-flag && make test)
```

**76. Minimum Window Substring**

```bash
(cd 0076-minimum-window-substring/v1-extend-from-each-start && make test)
(cd 0076-minimum-window-substring/v2-sliding-window-with-counts && make test)
```

**77. Combinations**

```bash
(cd 0077-combinations/v1-filter-all-bit-patterns && make test)
(cd 0077-combinations/v2-backtracking-with-pruning && make test)
```

**78. Subsets**

```bash
(cd 0078-subsets/v1-bitmask-enumeration && make test)
(cd 0078-subsets/v2-backtracking && make test)
```

**79. Word Search**

```bash
(cd 0079-word-search/v1-extend-all-paths-at-the-same-time && make test)
(cd 0079-word-search/v2-dfs-backtracking && make test)
```

**80. Remove Duplicates from Sorted Array II**

```bash
(cd 0080-remove-duplicates-from-sorted-array-ii/v1-count-the-values && make test)
(cd 0080-remove-duplicates-from-sorted-array-ii/v2-compare-two-back && make test)
```

**81. Search in Rotated Sorted Array II**

```bash
(cd 0081-search-in-rotated-sorted-array-ii/v1-linear-search && make test)
(cd 0081-search-in-rotated-sorted-array-ii/v2-binary-search-with-duplicate-skipping && make test)
```

**82. Remove Duplicates from Sorted List II**

```bash
(cd 0082-remove-duplicates-from-sorted-list-ii/v1-count-first && make test)
(cd 0082-remove-duplicates-from-sorted-list-ii/v2-skip-whole-runs && make test)
```

**83. Remove Duplicates from Sorted List**

```bash
(cd 0083-remove-duplicates-from-sorted-list/v1-recursion && make test)
(cd 0083-remove-duplicates-from-sorted-list/v2-skip-equal-neighbours && make test)
```

**84. Largest Rectangle in Histogram**

```bash
(cd 0084-largest-rectangle-in-histogram/v1-extend-from-each-bar && make test)
(cd 0084-largest-rectangle-in-histogram/v2-monotonic-stack && make test)
```

**85. Maximal Rectangle**

```bash
(cd 0085-maximal-rectangle/v1-widths-from-the-right && make test)
(cd 0085-maximal-rectangle/v2-row-histograms-monotonic-stack && make test)
```

**86. Partition List**

```bash
(cd 0086-partition-list/v1-collect-the-values && make test)
(cd 0086-partition-list/v2-two-chains && make test)
```

**87. Scramble String**

```bash
(cd 0087-scramble-string/v1-memoized-recursion-with-pruning && make test)
(cd 0087-scramble-string/v2-table-by-length && make test)
```

**88. Merge Sorted Array**

```bash
(cd 0088-merge-sorted-array/v1-copy-and-sort && make test)
(cd 0088-merge-sorted-array/v2-three-pointers-from-the-back && make test)
```

**89. Gray Code**

```bash
(cd 0089-gray-code/v1-mirror-the-list && make test)
(cd 0089-gray-code/v2-formula-i-i-1 && make test)
```

**90. Subsets II**

```bash
(cd 0090-subsets-ii/v1-all-selections-and-a-set && make test)
(cd 0090-subsets-ii/v2-sorted-backtracking-with-skips && make test)
```

**91. Decode Ways**

```bash
(cd 0091-decode-ways/v1-recursion && make test)
(cd 0091-decode-ways/v2-two-rolling-variables && make test)
```

**92. Reverse Linked List II**

```bash
(cd 0092-reverse-linked-list-ii/v1-swap-the-values && make test)
(cd 0092-reverse-linked-list-ii/v2-one-pass-head-insertion && make test)
```

**93. Restore IP Addresses**

```bash
(cd 0093-restore-ip-addresses/v1-three-nested-loops && make test)
(cd 0093-restore-ip-addresses/v2-backtracking-over-four-parts && make test)
```

**94. Binary Tree Inorder Traversal**

```bash
(cd 0094-binary-tree-inorder-traversal/v1-recursive && make test)
(cd 0094-binary-tree-inorder-traversal/v2-iterative-with-a-stack && make test)
```

**95. Unique Binary Search Trees II**

```bash
(cd 0095-unique-binary-search-trees-ii/v1-recursive-generation && make test)
(cd 0095-unique-binary-search-trees-ii/v2-insert-the-largest-number && make test)
```

**96. Unique Binary Search Trees**

```bash
(cd 0096-unique-binary-search-trees/v1-recursion-over-the-root && make test)
(cd 0096-unique-binary-search-trees/v2-catalan-dp && make test)
(cd 0096-unique-binary-search-trees/v3-catalan-formula && make test)
```

**97. Interleaving String**

```bash
(cd 0097-interleaving-string/v1-2d-dp-table && make test)
(cd 0097-interleaving-string/v2-1d-dp && make test)
```

**98. Validate Binary Search Tree**

```bash
(cd 0098-validate-binary-search-tree/v1-in-order-must-increase && make test)
(cd 0098-validate-binary-search-tree/v2-bounds-recursion && make test)
```

**99. Recover Binary Search Tree**

```bash
(cd 0099-recover-binary-search-tree/v1-sort-the-values && make test)
(cd 0099-recover-binary-search-tree/v2-in-order-scan-for-inversions && make test)
```

**100. Same Tree**

```bash
(cd 0100-same-tree/v1-queue-of-pairs && make test)
(cd 0100-same-tree/v2-recursive-comparison && make test)
```

**101. Symmetric Tree**

```bash
(cd 0101-symmetric-tree/v1-iterative-queue-of-pairs && make test)
(cd 0101-symmetric-tree/v2-recursive-mirror-check && make test)
```

**102. Binary Tree Level Order Traversal**

```bash
(cd 0102-binary-tree-level-order-traversal/v1-recursion-with-depth && make test)
(cd 0102-binary-tree-level-order-traversal/v2-queue-level-by-level && make test)
```

**103. Binary Tree Zigzag Level Order Traversal**

```bash
(cd 0103-binary-tree-zigzag-level-order-traversal/v1-normal-levels-then-reverse && make test)
(cd 0103-binary-tree-zigzag-level-order-traversal/v2-bfs-with-alternating-direction && make test)
```

**104. Maximum Depth of Binary Tree**

```bash
(cd 0104-maximum-depth-of-binary-tree/v1-level-order-bfs && make test)
(cd 0104-maximum-depth-of-binary-tree/v2-recursive-dfs && make test)
```

**105. Construct Binary Tree from Preorder and Inorder Traversal**

```bash
(cd 0105-construct-binary-tree-from-preorder-and-inorder-traversal/v1-linear-search-for-the-root && make test)
(cd 0105-construct-binary-tree-from-preorder-and-inorder-traversal/v2-hash-map-of-inorder-positions && make test)
```

**106. Construct Binary Tree from Inorder and Postorder Traversal**

```bash
(cd 0106-construct-binary-tree-from-inorder-and-postorder-traversal/v1-cut-the-arrays && make test)
(cd 0106-construct-binary-tree-from-inorder-and-postorder-traversal/v2-hash-map-walk-postorder-backwards && make test)
```

**107. Binary Tree Level Order Traversal II**

```bash
(cd 0107-binary-tree-level-order-traversal-ii/v1-bfs-prepend-levels && make test)
(cd 0107-binary-tree-level-order-traversal-ii/v2-depth-first-search && make test)
```

**108. Convert Sorted Array to Binary Search Tree**

```bash
(cd 0108-convert-sorted-array-to-binary-search-tree/v1-middle-element-as-root && make test)
(cd 0108-convert-sorted-array-to-binary-search-tree/v2-queue-of-ranges && make test)
```

**109. Convert Sorted List to Binary Search Tree**

```bash
(cd 0109-convert-sorted-list-to-binary-search-tree/v1-find-the-middle-each-time && make test)
(cd 0109-convert-sorted-list-to-binary-search-tree/v2-copy-the-values-first && make test)
(cd 0109-convert-sorted-list-to-binary-search-tree/v3-in-order-simulation && make test)
```

**110. Balanced Binary Tree**

```bash
(cd 0110-balanced-binary-tree/v1-measure-heights-at-each-node && make test)
(cd 0110-balanced-binary-tree/v2-height-with-early-exit && make test)
```

**111. Minimum Depth of Binary Tree**

```bash
(cd 0111-minimum-depth-of-binary-tree/v1-recursion && make test)
(cd 0111-minimum-depth-of-binary-tree/v2-bfs-to-the-first-leaf && make test)
```

**112. Path Sum**

```bash
(cd 0112-path-sum/v1-stack-with-sums && make test)
(cd 0112-path-sum/v2-recursive-dfs && make test)
```

**113. Path Sum II**

```bash
(cd 0113-path-sum-ii/v1-queue-with-whole-paths && make test)
(cd 0113-path-sum-ii/v2-dfs-with-backtracking && make test)
```

**114. Flatten Binary Tree to Linked List**

```bash
(cd 0114-flatten-binary-tree-to-linked-list/v1-preorder-list-then-relink && make test)
(cd 0114-flatten-binary-tree-to-linked-list/v2-in-place-splicing-o-1-space && make test)
```

**115. Distinct Subsequences**

```bash
(cd 0115-distinct-subsequences/v1-recursion && make test)
(cd 0115-distinct-subsequences/v2-1d-dp && make test)
```

**116. Populating Next Right Pointers in Each Node**

```bash
(cd 0116-populating-next-right-pointers-in-each-node/v1-queue-by-levels && make test)
(cd 0116-populating-next-right-pointers-in-each-node/v2-use-the-level-above && make test)
```

**117. Populating Next Right Pointers in Each Node II**

```bash
(cd 0117-populating-next-right-pointers-in-each-node-ii/v1-bfs-with-a-queue && make test)
(cd 0117-populating-next-right-pointers-in-each-node-ii/v2-level-walk-with-o-1-space && make test)
```

**118. Pascal's Triangle**

```bash
(cd 0118-pascals-triangle/v1-row-by-row && make test)
(cd 0118-pascals-triangle/v2-direct-formula && make test)
```

**119. Pascal's Triangle II**

```bash
(cd 0119-pascals-triangle-ii/v1-build-the-whole-triangle && make test)
(cd 0119-pascals-triangle-ii/v2-one-row-updated-right-to-left && make test)
(cd 0119-pascals-triangle-ii/v3-direct-formula && make test)
```

**120. Triangle**

```bash
(cd 0120-triangle/v1-recursion && make test)
(cd 0120-triangle/v2-bottom-up-with-one-row && make test)
```

**121. Best Time to Buy and Sell Stock**

```bash
(cd 0121-best-time-to-buy-and-sell-stock/v1-brute-force && make test)
(cd 0121-best-time-to-buy-and-sell-stock/v2-one-pass-running-minimum && make test)
```

**122. Best Time to Buy and Sell Stock II**

```bash
(cd 0122-best-time-to-buy-and-sell-stock-ii/v1-with-and-without-a-share && make test)
(cd 0122-best-time-to-buy-and-sell-stock-ii/v2-greedy-daily-gains && make test)
```

**123. Best Time to Buy and Sell Stock III**

```bash
(cd 0123-best-time-to-buy-and-sell-stock-iii/v1-split-the-time && make test)
(cd 0123-best-time-to-buy-and-sell-stock-iii/v2-best-trade-before-and-after && make test)
(cd 0123-best-time-to-buy-and-sell-stock-iii/v3-four-state-machine && make test)
```

**124. Binary Tree Maximum Path Sum**

```bash
(cd 0124-binary-tree-maximum-path-sum/v1-test-every-node-as-the-top && make test)
(cd 0124-binary-tree-maximum-path-sum/v2-post-order-dfs-with-gains && make test)
```

**125. Valid Palindrome**

```bash
(cd 0125-valid-palindrome/v1-clean-and-reverse && make test)
(cd 0125-valid-palindrome/v2-two-pointers && make test)
```

**126. Word Ladder II**

```bash
(cd 0126-word-ladder-ii/v1-bfs-over-whole-paths && make test)
(cd 0126-word-ladder-ii/v2-bfs-distances-then-backtrack && make test)
```

**127. Word Ladder**

```bash
(cd 0127-word-ladder/v1-one-directional-bfs && make test)
(cd 0127-word-ladder/v2-bidirectional-bfs && make test)
```

**128. Longest Consecutive Sequence**

```bash
(cd 0128-longest-consecutive-sequence/v1-sort-and-scan && make test)
(cd 0128-longest-consecutive-sequence/v2-hash-set-count-from-run-starts && make test)
```

**129. Sum Root to Leaf Numbers**

```bash
(cd 0129-sum-root-to-leaf-numbers/v1-collect-all-numbers-as-text && make test)
(cd 0129-sum-root-to-leaf-numbers/v2-dfs-carrying-the-number && make test)
```

**130. Surrounded Regions**

```bash
(cd 0130-surrounded-regions/v1-test-each-region && make test)
(cd 0130-surrounded-regions/v2-flood-fill-from-the-border && make test)
```

**131. Palindrome Partitioning**

```bash
(cd 0131-palindrome-partitioning/v1-all-cuts-as-bits && make test)
(cd 0131-palindrome-partitioning/v2-backtracking-over-prefixes && make test)
```

**132. Palindrome Partitioning II**

```bash
(cd 0132-palindrome-partitioning-ii/v1-recursion-over-the-first-part && make test)
(cd 0132-palindrome-partitioning-ii/v2-centre-expansion-cut-dp && make test)
```

**133. Clone Graph**

```bash
(cd 0133-clone-graph/v1-recursive-dfs-with-a-clone-map && make test)
(cd 0133-clone-graph/v2-bfs-with-a-clone-map && make test)
```

**134. Gas Station**

```bash
(cd 0134-gas-station/v1-simulate-every-start && make test)
(cd 0134-gas-station/v2-greedy-single-pass && make test)
```

**135. Candy**

```bash
(cd 0135-candy/v1-correct-until-nothing-changes && make test)
(cd 0135-candy/v2-two-passes && make test)
```

**136. Single Number**

```bash
(cd 0136-single-number/v1-hash-set-toggling && make test)
(cd 0136-single-number/v2-xor-everything && make test)
```

**137. Single Number II**

```bash
(cd 0137-single-number-ii/v1-count-each-bit-position && make test)
(cd 0137-single-number-ii/v2-ones-twos-bit-counters && make test)
```

**138. Copy List with Random Pointer**

```bash
(cd 0138-copy-list-with-random-pointer/v1-old-to-new-hash-map && make test)
(cd 0138-copy-list-with-random-pointer/v2-interleaved-copies && make test)
```

**139. Word Break**

```bash
(cd 0139-word-break/v1-search-over-positions && make test)
(cd 0139-word-break/v2-dp-over-prefixes && make test)
```

**140. Word Break II**

```bash
(cd 0140-word-break-ii/v1-backtracking-without-memory && make test)
(cd 0140-word-break-ii/v2-memoized-backtracking && make test)
```

**141. Linked List Cycle**

```bash
(cd 0141-linked-list-cycle/v1-visited-node-set && make test)
(cd 0141-linked-list-cycle/v2-floyd-fast-and-slow-pointers && make test)
```

**142. Linked List Cycle II**

```bash
(cd 0142-linked-list-cycle-ii/v1-visited-node-set && make test)
(cd 0142-linked-list-cycle-ii/v2-floyd-meet-then-find-the-entrance && make test)
```

**143. Reorder List**

```bash
(cd 0143-reorder-list/v1-nodes-in-an-array && make test)
(cd 0143-reorder-list/v2-split-reverse-merge && make test)
```

**144. Binary Tree Preorder Traversal**

```bash
(cd 0144-binary-tree-preorder-traversal/v1-recursion && make test)
(cd 0144-binary-tree-preorder-traversal/v2-iterative-with-a-stack && make test)
(cd 0144-binary-tree-preorder-traversal/v3-morris-traversal && make test)
```

**145. Binary Tree Postorder Traversal**

```bash
(cd 0145-binary-tree-postorder-traversal/v1-recursion && make test)
(cd 0145-binary-tree-postorder-traversal/v2-reversed-modified-preorder && make test)
(cd 0145-binary-tree-postorder-traversal/v3-remember-the-last-written-node && make test)
```

**146. LRU Cache**

```bash
(cd 0146-lru-cache/v1-list-in-order-of-use && make test)
(cd 0146-lru-cache/v2-hash-map-doubly-linked-list && make test)
```

**147. Insertion Sort List**

```bash
(cd 0147-insertion-sort-list/v1-sort-the-values-in-an-array && make test)
(cd 0147-insertion-sort-list/v2-splice-into-a-sorted-list && make test)
```

**148. Sort List**

```bash
(cd 0148-sort-list/v1-top-down-merge-sort && make test)
(cd 0148-sort-list/v2-bottom-up-merge-sort-o-1-space && make test)
```

**149. Max Points on a Line**

```bash
(cd 0149-max-points-on-a-line/v1-test-every-line && make test)
(cd 0149-max-points-on-a-line/v2-slope-counting-per-anchor && make test)
```

**150. Evaluate Reverse Polish Notation**

```bash
(cd 0150-evaluate-reverse-polish-notation/v1-replace-step-by-step && make test)
(cd 0150-evaluate-reverse-polish-notation/v2-operand-stack && make test)
```

**151. Reverse Words in a String**

```bash
(cd 0151-reverse-words-in-a-string/v1-split-reverse-join && make test)
(cd 0151-reverse-words-in-a-string/v2-manual-right-to-left-scan && make test)
```

**152. Maximum Product Subarray**

```bash
(cd 0152-maximum-product-subarray/v1-all-subarrays && make test)
(cd 0152-maximum-product-subarray/v2-max-and-min-running-products && make test)
```

**153. Find Minimum in Rotated Sorted Array**

```bash
(cd 0153-find-minimum-in-rotated-sorted-array/v1-look-for-the-break && make test)
(cd 0153-find-minimum-in-rotated-sorted-array/v2-binary-search-against-the-right-end && make test)
```

**154. Find Minimum in Rotated Sorted Array II**

```bash
(cd 0154-find-minimum-in-rotated-sorted-array-ii/v1-search-the-drop && make test)
(cd 0154-find-minimum-in-rotated-sorted-array-ii/v2-binary-search-with-duplicate-shrinking && make test)
```

**155. Min Stack**

```bash
(cd 0155-min-stack/v1-search-the-minimum && make test)
(cd 0155-min-stack/v2-value-and-minimum-pairs && make test)
```

**160. Intersection of Two Linked Lists**

```bash
(cd 0160-intersection-of-two-linked-lists/v1-remember-the-nodes && make test)
(cd 0160-intersection-of-two-linked-lists/v2-equal-rests && make test)
(cd 0160-intersection-of-two-linked-lists/v3-switching-pointers && make test)
```

**162. Find Peak Element**

```bash
(cd 0162-find-peak-element/v1-linear-scan && make test)
(cd 0162-find-peak-element/v2-binary-search-uphill && make test)
```

**164. Maximum Gap**

```bash
(cd 0164-maximum-gap/v1-sort-with-the-library && make test)
(cd 0164-maximum-gap/v2-radix-sort && make test)
(cd 0164-maximum-gap/v3-buckets-smaller-than-the-gap && make test)
```

**165. Compare Version Numbers**

```bash
(cd 0165-compare-version-numbers/v1-split-at-the-points && make test)
(cd 0165-compare-version-numbers/v2-revision-wise-parsing && make test)
```

**166. Fraction to Recurring Decimal**

```bash
(cd 0166-fraction-to-recurring-decimal/v1-search-repeated-remainders-in-a-list && make test)
(cd 0166-fraction-to-recurring-decimal/v2-long-division-with-a-remainder-map && make test)
```

**167. Two Sum II - Input Array Is Sorted**

```bash
(cd 0167-two-sum-ii-input-array-is-sorted/v1-binary-search-for-the-partner && make test)
(cd 0167-two-sum-ii-input-array-is-sorted/v2-two-pointers && make test)
```

**168. Excel Sheet Column Title**

```bash
(cd 0168-excel-sheet-column-title/v1-length-first && make test)
(cd 0168-excel-sheet-column-title/v2-bijective-base-26 && make test)
```

**169. Majority Element**

```bash
(cd 0169-majority-element/v1-hash-map-counting && make test)
(cd 0169-majority-element/v2-sort-and-take-the-middle && make test)
(cd 0169-majority-element/v3-boyer-moore-voting && make test)
```

**171. Excel Sheet Column Number**

```bash
(cd 0171-excel-sheet-column-number/v1-place-values-from-the-right && make test)
(cd 0171-excel-sheet-column-number/v2-horner-s-rule-in-base-26 && make test)
```

**172. Factorial Trailing Zeroes**

```bash
(cd 0172-factorial-trailing-zeroes/v1-count-the-fives-of-each-number && make test)
(cd 0172-factorial-trailing-zeroes/v2-count-factors-of-five && make test)
```

**173. Binary Search Tree Iterator**

```bash
(cd 0173-binary-search-tree-iterator/v1-flatten-to-a-list-first && make test)
(cd 0173-binary-search-tree-iterator/v2-controlled-stack && make test)
```

**174. Dungeon Game**

```bash
(cd 0174-dungeon-game/v1-binary-search-the-starting-health && make test)
(cd 0174-dungeon-game/v2-dp-from-the-end && make test)
```

**179. Largest Number**

```bash
(cd 0179-largest-number/v1-select-the-best-number-each-time && make test)
(cd 0179-largest-number/v2-sort-by-concatenation-order && make test)
```

**187. Repeated DNA Sequences**

```bash
(cd 0187-repeated-dna-sequences/v1-set-of-substrings && make test)
(cd 0187-repeated-dna-sequences/v2-rolling-2-bit-encoding && make test)
```

**188. Best Time to Buy and Sell Stock IV**

```bash
(cd 0188-best-time-to-buy-and-sell-stock-iv/v1-table-of-trades-and-days && make test)
(cd 0188-best-time-to-buy-and-sell-stock-iv/v2-k-state-machine && make test)
```

**189. Rotate Array**

```bash
(cd 0189-rotate-array/v1-extra-array && make test)
(cd 0189-rotate-array/v2-triple-reversal && make test)
```

**190. Reverse Bits**

```bash
(cd 0190-reverse-bits/v1-swap-halves-divide-and-conquer && make test)
(cd 0190-reverse-bits/v2-bit-by-bit-shifting && make test)
```

**191. Number of 1 Bits**

```bash
(cd 0191-number-of-1-bits/v1-check-all-32-bits && make test)
(cd 0191-number-of-1-bits/v2-clear-lowest-set-bit && make test)
```

**198. House Robber**

```bash
(cd 0198-house-robber/v1-dp-table && make test)
(cd 0198-house-robber/v2-two-rolling-variables && make test)
```

**199. Binary Tree Right Side View**

```bash
(cd 0199-binary-tree-right-side-view/v1-right-first-dfs && make test)
(cd 0199-binary-tree-right-side-view/v2-level-order-bfs && make test)
```

**200. Number of Islands**

```bash
(cd 0200-number-of-islands/v1-bfs-flood-fill && make test)
(cd 0200-number-of-islands/v2-dfs-flood-fill && make test)
```

**201. Bitwise AND of Numbers Range**

```bash
(cd 0201-bitwise-and-of-numbers-range/v1-combine-all-numbers && make test)
(cd 0201-bitwise-and-of-numbers-range/v2-common-prefix-by-shifting && make test)
(cd 0201-bitwise-and-of-numbers-range/v3-remove-the-lowest-ones && make test)
```

**202. Happy Number**

```bash
(cd 0202-happy-number/v1-seen-set && make test)
(cd 0202-happy-number/v2-floyd-cycle-detection && make test)
```

**203. Remove Linked List Elements**

```bash
(cd 0203-remove-linked-list-elements/v1-recursion && make test)
(cd 0203-remove-linked-list-elements/v2-dummy-node && make test)
```

**204. Count Primes**

```bash
(cd 0204-count-primes/v1-trial-division && make test)
(cd 0204-count-primes/v2-sieve-of-eratosthenes && make test)
```

**205. Isomorphic Strings**

```bash
(cd 0205-isomorphic-strings/v1-compare-first-positions && make test)
(cd 0205-isomorphic-strings/v2-two-way-mapping && make test)
```

**206. Reverse Linked List**

```bash
(cd 0206-reverse-linked-list/v1-recursive && make test)
(cd 0206-reverse-linked-list/v2-iterative-pointer-reversal && make test)
```

**207. Course Schedule**

```bash
(cd 0207-course-schedule/v1-dfs-cycle-detection && make test)
(cd 0207-course-schedule/v2-kahn-s-topological-sort && make test)
```

**208. Implement Trie (Prefix Tree)**

```bash
(cd 0208-implement-trie-prefix-tree/v1-sorted-set-of-words && make test)
(cd 0208-implement-trie-prefix-tree/v2-array-of-children-trie && make test)
```

**209. Minimum Size Subarray Sum**

```bash
(cd 0209-minimum-size-subarray-sum/v1-prefix-sums-binary-search && make test)
(cd 0209-minimum-size-subarray-sum/v2-sliding-window && make test)
```

**210. Course Schedule II**

```bash
(cd 0210-course-schedule-ii/v1-depth-first-search && make test)
(cd 0210-course-schedule-ii/v2-kahn-s-topological-sort && make test)
```

**211. Design Add and Search Words Data Structure**

```bash
(cd 0211-design-add-and-search-words-data-structure/v1-words-by-length && make test)
(cd 0211-design-add-and-search-words-data-structure/v2-trie-with-wildcard-dfs && make test)
```

**212. Word Search II**

```bash
(cd 0212-word-search-ii/v1-separate-dfs-for-every-word && make test)
(cd 0212-word-search-ii/v2-trie-backtracking && make test)
```

**213. House Robber II**

```bash
(cd 0213-house-robber-ii/v1-recursion-for-both-rows && make test)
(cd 0213-house-robber-ii/v2-two-linear-passes && make test)
```

**214. Shortest Palindrome**

```bash
(cd 0214-shortest-palindrome/v1-test-every-prefix && make test)
(cd 0214-shortest-palindrome/v2-kmp-on-s-reverse && make test)
```

**215. Kth Largest Element in an Array**

```bash
(cd 0215-kth-largest-element-in-an-array/v1-sort && make test)
(cd 0215-kth-largest-element-in-an-array/v2-min-heap-of-size-k && make test)
(cd 0215-kth-largest-element-in-an-array/v3-quickselect && make test)
```

**216. Combination Sum III**

```bash
(cd 0216-combination-sum-iii/v1-test-all-bit-patterns && make test)
(cd 0216-combination-sum-iii/v2-backtracking-over-digits-1-9 && make test)
```

**217. Contains Duplicate**

```bash
(cd 0217-contains-duplicate/v1-sort-and-compare-neighbours && make test)
(cd 0217-contains-duplicate/v2-hash-set && make test)
```

**218. The Skyline Problem**

```bash
(cd 0218-the-skyline-problem/v1-height-at-every-edge && make test)
(cd 0218-the-skyline-problem/v2-sweep-line-with-a-max-heap && make test)
```

**219. Contains Duplicate II**

```bash
(cd 0219-contains-duplicate-ii/v1-check-the-next-k-values && make test)
(cd 0219-contains-duplicate-ii/v2-last-index-map && make test)
```

**220. Contains Duplicate III**

```bash
(cd 0220-contains-duplicate-iii/v1-check-every-nearby-pair && make test)
(cd 0220-contains-duplicate-iii/v2-ordered-window-with-a-sorted-array && make test)
(cd 0220-contains-duplicate-iii/v3-buckets-over-a-sliding-window && make test)
```

**221. Maximal Square**

```bash
(cd 0221-maximal-square/v1-widths-from-the-right && make test)
(cd 0221-maximal-square/v2-dp-on-square-sides && make test)
```

**222. Count Complete Tree Nodes**

```bash
(cd 0222-count-complete-tree-nodes/v1-count-every-node && make test)
(cd 0222-count-complete-tree-nodes/v2-perfect-subtree-shortcut && make test)
```

**223. Rectangle Area**

```bash
(cd 0223-rectangle-area/v1-cut-the-plane-into-stripes && make test)
(cd 0223-rectangle-area/v2-inclusion-exclusion && make test)
```

**224. Basic Calculator**

```bash
(cd 0224-basic-calculator/v1-recursion-for-brackets && make test)
(cd 0224-basic-calculator/v2-sign-stack && make test)
```

**225. Implement Stack using Queues**

```bash
(cd 0225-implement-stack-using-queues/v1-two-queues && make test)
(cd 0225-implement-stack-using-queues/v2-one-queue-with-rotation && make test)
```

**226. Invert Binary Tree**

```bash
(cd 0226-invert-binary-tree/v1-iterative-bfs && make test)
(cd 0226-invert-binary-tree/v2-recursive-swap && make test)
```

**227. Basic Calculator II**

```bash
(cd 0227-basic-calculator-ii/v1-stack-of-terms && make test)
(cd 0227-basic-calculator-ii/v2-running-sum-with-the-last-term && make test)
```

**228. Summary Ranges**

```bash
(cd 0228-summary-ranges/v1-single-scan && make test)
(cd 0228-summary-ranges/v2-jump-to-the-end-of-each-run && make test)
```

**229. Majority Element II**

```bash
(cd 0229-majority-element-ii/v1-count-all-numbers && make test)
(cd 0229-majority-element-ii/v2-two-candidate-voting && make test)
```

**230. Kth Smallest Element in a BST**

```bash
(cd 0230-kth-smallest-element-in-a-bst/v1-full-in-order-list && make test)
(cd 0230-kth-smallest-element-in-a-bst/v2-iterative-in-order-stop-early && make test)
```

**231. Power of Two**

```bash
(cd 0231-power-of-two/v1-halve-repeatedly && make test)
(cd 0231-power-of-two/v2-clear-the-lowest-set-bit && make test)
```

**232. Implement Queue using Stacks**

```bash
(cd 0232-implement-queue-using-stacks/v1-move-at-each-push && make test)
(cd 0232-implement-queue-using-stacks/v2-two-stacks-lazy-transfer && make test)
```

**233. Number of Digit One**

```bash
(cd 0233-number-of-digit-one/v1-look-at-every-number && make test)
(cd 0233-number-of-digit-one/v2-count-per-decimal-position && make test)
```

**234. Palindrome Linked List**

```bash
(cd 0234-palindrome-linked-list/v1-copy-the-values && make test)
(cd 0234-palindrome-linked-list/v2-reverse-second-half && make test)
```

**235. Lowest Common Ancestor of a Binary Search Tree**

```bash
(cd 0235-lowest-common-ancestor-of-a-binary-search-tree/v1-compare-both-paths && make test)
(cd 0235-lowest-common-ancestor-of-a-binary-search-tree/v2-walk-down-by-value && make test)
```

**236. Lowest Common Ancestor of a Binary Tree**

```bash
(cd 0236-lowest-common-ancestor-of-a-binary-tree/v1-parent-map-and-ancestor-set && make test)
(cd 0236-lowest-common-ancestor-of-a-binary-tree/v2-recursive-search && make test)
```

**237. Delete Node in a Linked List**

```bash
(cd 0237-delete-node-in-a-linked-list/v1-move-all-following-values && make test)
(cd 0237-delete-node-in-a-linked-list/v2-copy-the-next-node && make test)
```

**238. Product of Array Except Self**

```bash
(cd 0238-product-of-array-except-self/v1-prefix-and-suffix-arrays && make test)
(cd 0238-product-of-array-except-self/v2-output-array-running-suffix && make test)
```

**239. Sliding Window Maximum**

```bash
(cd 0239-sliding-window-maximum/v1-search-every-window && make test)
(cd 0239-sliding-window-maximum/v2-max-heap-with-late-removal && make test)
(cd 0239-sliding-window-maximum/v3-monotonic-deque && make test)
```

**240. Search a 2D Matrix II**

```bash
(cd 0240-search-a-2d-matrix-ii/v1-binary-search-in-each-row && make test)
(cd 0240-search-a-2d-matrix-ii/v2-staircase-from-the-top-right && make test)
```

**241. Different Ways to Add Parentheses**

```bash
(cd 0241-different-ways-to-add-parentheses/v1-cut-the-text-at-every-operator && make test)
(cd 0241-different-ways-to-add-parentheses/v2-results-of-every-part && make test)
```

**242. Valid Anagram**

```bash
(cd 0242-valid-anagram/v1-sort-both-strings && make test)
(cd 0242-valid-anagram/v2-letter-counts && make test)
```

**257. Binary Tree Paths**

```bash
(cd 0257-binary-tree-paths/v1-stack-with-texts && make test)
(cd 0257-binary-tree-paths/v2-dfs-carrying-the-path && make test)
```

**258. Add Digits**

```bash
(cd 0258-add-digits/v1-repeated-digit-sums && make test)
(cd 0258-add-digits/v2-digital-root-formula && make test)
```

**260. Single Number III**

```bash
(cd 0260-single-number-iii/v1-set-of-open-numbers && make test)
(cd 0260-single-number-iii/v2-xor-and-split-by-a-differing-bit && make test)
```

**263. Ugly Number**

```bash
(cd 0263-ugly-number/v1-find-all-prime-factors && make test)
(cd 0263-ugly-number/v2-divide-out-2-3-and-5 && make test)
```

**264. Ugly Number II**

```bash
(cd 0264-ugly-number-ii/v1-min-heap-with-a-seen-set && make test)
(cd 0264-ugly-number-ii/v2-three-pointers && make test)
```

**268. Missing Number**

```bash
(cd 0268-missing-number/v1-gauss-sum && make test)
(cd 0268-missing-number/v2-xor-indices-and-values && make test)
```

**273. Integer to English Words**

```bash
(cd 0273-integer-to-english-words/v1-recursion-by-the-largest-unit && make test)
(cd 0273-integer-to-english-words/v2-three-digit-groups && make test)
```

**274. H-Index**

```bash
(cd 0274-h-index/v1-sort-descending && make test)
(cd 0274-h-index/v2-counting-buckets && make test)
```

**278. First Bad Version**

```bash
(cd 0278-first-bad-version/v1-binary-search-for-the-boundary && make test)
(cd 0278-first-bad-version/v2-jumps-by-powers-of-two && make test)
```

**279. Perfect Squares**

```bash
(cd 0279-perfect-squares/v1-recursion && make test)
(cd 0279-perfect-squares/v2-dp-over-amounts && make test)
(cd 0279-perfect-squares/v3-theorem-of-lagrange && make test)
```

**282. Expression Add Operators**

```bash
(cd 0282-expression-add-operators/v1-build-and-evaluate-all-expressions && make test)
(cd 0282-expression-add-operators/v2-backtracking-with-the-last-operand && make test)
```

**283. Move Zeroes**

```bash
(cd 0283-move-zeroes/v1-copy-to-a-second-array && make test)
(cd 0283-move-zeroes/v2-swap-with-write-pointer && make test)
```

**284. Peeking Iterator**

```bash
(cd 0284-peeking-iterator/v1-copy-everything && make test)
(cd 0284-peeking-iterator/v2-cache-the-next-element && make test)
```

**287. Find the Duplicate Number**

```bash
(cd 0287-find-the-duplicate-number/v1-seen-set && make test)
(cd 0287-find-the-duplicate-number/v2-floyd-cycle-detection && make test)
```

**289. Game of Life**

```bash
(cd 0289-game-of-life/v1-copy-of-the-board && make test)
(cd 0289-game-of-life/v2-in-place-two-bit-states && make test)
```

**290. Word Pattern**

```bash
(cd 0290-word-pattern/v1-compare-first-positions && make test)
(cd 0290-word-pattern/v2-two-way-mapping && make test)
```

**292. Nim Game**

```bash
(cd 0292-nim-game/v1-winning-positions-step-by-step && make test)
(cd 0292-nim-game/v2-multiples-of-four-lose && make test)
```

**295. Find Median from Data Stream**

```bash
(cd 0295-find-median-from-data-stream/v1-sorted-list-with-binary-insertion && make test)
(cd 0295-find-median-from-data-stream/v2-two-heaps && make test)
```

**297. Serialize and Deserialize Binary Tree**

```bash
(cd 0297-serialize-and-deserialize-binary-tree/v1-explicit-stack && make test)
(cd 0297-serialize-and-deserialize-binary-tree/v2-preorder-with-null-markers && make test)
```

**299. Bulls and Cows**

```bash
(cd 0299-bulls-and-cows/v1-bulls-first-then-cows && make test)
(cd 0299-bulls-and-cows/v2-one-pass-with-a-signed-tally && make test)
```

**300. Longest Increasing Subsequence**

```bash
(cd 0300-longest-increasing-subsequence/v1-quadratic-dp && make test)
(cd 0300-longest-increasing-subsequence/v2-tails-array-binary-search && make test)
```

**301. Remove Invalid Parentheses**

```bash
(cd 0301-remove-invalid-parentheses/v1-bfs-by-number-of-removals && make test)
(cd 0301-remove-invalid-parentheses/v2-dfs-with-counted-removals && make test)
```

**303. Range Sum Query - Immutable**

```bash
(cd 0303-range-sum-query-immutable/v1-add-for-each-question && make test)
(cd 0303-range-sum-query-immutable/v2-prefix-sums && make test)
```

**304. Range Sum Query 2D - Immutable**

```bash
(cd 0304-range-sum-query-2d-immutable/v1-add-the-cells-directly && make test)
(cd 0304-range-sum-query-2d-immutable/v2-prefix-sums-per-row && make test)
(cd 0304-range-sum-query-2d-immutable/v3-2-d-prefix-sums && make test)
```

**307. Range Sum Query - Mutable**

```bash
(cd 0307-range-sum-query-mutable/v1-plain-array-sum-on-demand && make test)
(cd 0307-range-sum-query-mutable/v2-fenwick-binary-indexed-tree && make test)
```

**309. Best Time to Buy and Sell Stock with Cooldown**

```bash
(cd 0309-best-time-to-buy-and-sell-stock-with-cooldown/v1-recursion-over-the-days && make test)
(cd 0309-best-time-to-buy-and-sell-stock-with-cooldown/v2-three-state-machine && make test)
```

**310. Minimum Height Trees**

```bash
(cd 0310-minimum-height-trees/v1-measure-every-root && make test)
(cd 0310-minimum-height-trees/v2-peel-leaves-to-the-centre && make test)
```

**312. Burst Balloons**

```bash
(cd 0312-burst-balloons/v1-try-all-orders && make test)
(cd 0312-burst-balloons/v2-interval-dp-on-the-last-balloon && make test)
```

**313. Super Ugly Number**

```bash
(cd 0313-super-ugly-number/v1-heap-of-candidates && make test)
(cd 0313-super-ugly-number/v2-one-pointer-per-prime && make test)
```

**315. Count of Smaller Numbers After Self**

```bash
(cd 0315-count-of-smaller-numbers-after-self/v1-brute-force && make test)
(cd 0315-count-of-smaller-numbers-after-self/v2-merge-sort-counting-inversions && make test)
```

**316. Remove Duplicate Letters**

```bash
(cd 0316-remove-duplicate-letters/v1-pick-the-best-first-letter && make test)
(cd 0316-remove-duplicate-letters/v2-greedy-stack && make test)
```

**318. Maximum Product of Word Lengths**

```bash
(cd 0318-maximum-product-of-word-lengths/v1-compare-the-letters-directly && make test)
(cd 0318-maximum-product-of-word-lengths/v2-letter-bitmasks && make test)
```

**319. Bulb Switcher**

```bash
(cd 0319-bulb-switcher/v1-count-the-squares-one-by-one && make test)
(cd 0319-bulb-switcher/v2-count-perfect-squares && make test)
```

**321. Create Maximum Number**

```bash
(cd 0321-create-maximum-number/v1-try-all-selections && make test)
(cd 0321-create-maximum-number/v2-best-subsequences-then-merge && make test)
```

**322. Coin Change**

```bash
(cd 0322-coin-change/v1-top-down-memoized-recursion && make test)
(cd 0322-coin-change/v2-bottom-up-dp && make test)
```

**324. Wiggle Sort II**

```bash
(cd 0324-wiggle-sort-ii/v1-sort-and-mix-two-halves && make test)
(cd 0324-wiggle-sort-ii/v2-fill-from-the-largest-with-counters && make test)
```

**326. Power of Three**

```bash
(cd 0326-power-of-three/v1-repeated-division && make test)
(cd 0326-power-of-three/v2-divisor-of-3-19 && make test)
```

**327. Count of Range Sum**

```bash
(cd 0327-count-of-range-sum/v1-all-subarrays && make test)
(cd 0327-count-of-range-sum/v2-merge-sort-on-prefix-sums && make test)
```

**328. Odd Even Linked List**

```bash
(cd 0328-odd-even-linked-list/v1-collect-in-two-passes && make test)
(cd 0328-odd-even-linked-list/v2-two-interleaved-chains && make test)
```

**329. Longest Increasing Path in a Matrix**

```bash
(cd 0329-longest-increasing-path-in-a-matrix/v1-search-without-memory && make test)
(cd 0329-longest-increasing-path-in-a-matrix/v2-memoized-dfs && make test)
```

**332. Reconstruct Itinerary**

```bash
(cd 0332-reconstruct-itinerary/v1-try-the-tickets-in-order && make test)
(cd 0332-reconstruct-itinerary/v2-hierholzer-with-sorted-destinations && make test)
```

**334. Increasing Triplet Subsequence**

```bash
(cd 0334-increasing-triplet-subsequence/v1-smaller-before-and-larger-behind && make test)
(cd 0334-increasing-triplet-subsequence/v2-two-smallest-tails && make test)
```

**336. Palindrome Pairs**

```bash
(cd 0336-palindrome-pairs/v1-test-all-pairs && make test)
(cd 0336-palindrome-pairs/v2-split-each-word-and-look-up-the-reverse && make test)
```

**337. House Robber III**

```bash
(cd 0337-house-robber-iii/v1-recursion-with-grandchildren && make test)
(cd 0337-house-robber-iii/v2-post-order-pair-dp && make test)
```

**338. Counting Bits**

```bash
(cd 0338-counting-bits/v1-count-each-number-alone && make test)
(cd 0338-counting-bits/v2-dp-on-i-1 && make test)
```

**341. Flatten Nested List Iterator**

```bash
(cd 0341-flatten-nested-list-iterator/v1-flatten-up-front && make test)
(cd 0341-flatten-nested-list-iterator/v2-lazy-stack-of-iterators && make test)
```

**342. Power of Four**

```bash
(cd 0342-power-of-four/v1-divide-by-four && make test)
(cd 0342-power-of-four/v2-single-bit-at-an-even-position && make test)
```

**343. Integer Break**

```bash
(cd 0343-integer-break/v1-dynamic-programming && make test)
(cd 0343-integer-break/v2-greedy-threes && make test)
```

**344. Reverse String**

```bash
(cd 0344-reverse-string/v1-second-array && make test)
(cd 0344-reverse-string/v2-two-pointers && make test)
```

**345. Reverse Vowels of a String**

```bash
(cd 0345-reverse-vowels-of-a-string/v1-collect-the-vowels && make test)
(cd 0345-reverse-vowels-of-a-string/v2-two-pointers && make test)
```

**347. Top K Frequent Elements**

```bash
(cd 0347-top-k-frequent-elements/v1-counting-min-heap-of-size-k && make test)
(cd 0347-top-k-frequent-elements/v2-counting-bucket-sort && make test)
```

**349. Intersection of Two Arrays**

```bash
(cd 0349-intersection-of-two-arrays/v1-compare-everything && make test)
(cd 0349-intersection-of-two-arrays/v2-sort-and-walk-together && make test)
(cd 0349-intersection-of-two-arrays/v3-hash-sets && make test)
```

**350. Intersection of Two Arrays II**

```bash
(cd 0350-intersection-of-two-arrays-ii/v1-strike-out-matches && make test)
(cd 0350-intersection-of-two-arrays-ii/v2-sort-and-walk-together && make test)
(cd 0350-intersection-of-two-arrays-ii/v3-hash-map-counts && make test)
```

**354. Russian Doll Envelopes**

```bash
(cd 0354-russian-doll-envelopes/v1-quadratic-dp && make test)
(cd 0354-russian-doll-envelopes/v2-sort-then-longest-increasing-subsequence && make test)
```

**355. Design Twitter**

```bash
(cd 0355-design-twitter/v1-one-list-of-all-posts && make test)
(cd 0355-design-twitter/v2-hash-maps-k-way-merge && make test)
```

**365. Water and Jug Problem**

```bash
(cd 0365-water-and-jug-problem/v1-search-all-states && make test)
(cd 0365-water-and-jug-problem/v2-greatest-common-divisor && make test)
```

**367. Valid Perfect Square**

```bash
(cd 0367-valid-perfect-square/v1-subtract-odd-numbers && make test)
(cd 0367-valid-perfect-square/v2-binary-search-on-the-root && make test)
```

**368. Largest Divisible Subset**

```bash
(cd 0368-largest-divisible-subset/v1-take-or-skip && make test)
(cd 0368-largest-divisible-subset/v2-sort-and-chain-divisors && make test)
```

**371. Sum of Two Integers**

```bash
(cd 0371-sum-of-two-integers/v1-add-bit-by-bit && make test)
(cd 0371-sum-of-two-integers/v2-xor-and-carry && make test)
```

**373. Find K Pairs with Smallest Sums**

```bash
(cd 0373-find-k-pairs-with-smallest-sums/v1-sort-all-pairs && make test)
(cd 0373-find-k-pairs-with-smallest-sums/v2-min-heap-over-row-heads && make test)
```

**374. Guess Number Higher or Lower**

```bash
(cd 0374-guess-number-higher-or-lower/v1-two-guesses-per-round && make test)
(cd 0374-guess-number-higher-or-lower/v2-binary-search-on-the-hint && make test)
```

**375. Guess Number Higher or Lower II**

```bash
(cd 0375-guess-number-higher-or-lower-ii/v1-plain-recursion && make test)
(cd 0375-guess-number-higher-or-lower-ii/v2-cheapest-worst-case-per-interval && make test)
```

**376. Wiggle Subsequence**

```bash
(cd 0376-wiggle-subsequence/v1-best-subsequence-ending-here && make test)
(cd 0376-wiggle-subsequence/v2-up-down-greedy && make test)
```

**377. Combination Sum IV**

```bash
(cd 0377-combination-sum-iv/v1-recursion-with-memory && make test)
(cd 0377-combination-sum-iv/v2-dp-over-the-target && make test)
```

**378. Kth Smallest Element in a Sorted Matrix**

```bash
(cd 0378-kth-smallest-element-in-a-sorted-matrix/v1-min-heap-over-rows && make test)
(cd 0378-kth-smallest-element-in-a-sorted-matrix/v2-binary-search-on-value && make test)
```

**380. Insert Delete GetRandom O(1)**

```bash
(cd 0380-insert-delete-getrandom-o1/v1-only-a-list && make test)
(cd 0380-insert-delete-getrandom-o1/v2-array-plus-hash-map && make test)
```

**381. Insert Delete GetRandom O(1) - Duplicates allowed**

```bash
(cd 0381-insert-delete-getrandom-o1-duplicates-allowed/v1-plain-list && make test)
(cd 0381-insert-delete-getrandom-o1-duplicates-allowed/v2-list-plus-lists-of-positions && make test)
```

**382. Linked List Random Node**

```bash
(cd 0382-linked-list-random-node/v1-copy-into-an-array && make test)
(cd 0382-linked-list-random-node/v2-reservoir-sampling && make test)
```

**383. Ransom Note**

```bash
(cd 0383-ransom-note/v1-strike-out-letters && make test)
(cd 0383-ransom-note/v2-letter-counts && make test)
```

**384. Shuffle an Array**

```bash
(cd 0384-shuffle-an-array/v1-draw-from-a-list && make test)
(cd 0384-shuffle-an-array/v2-fisher-yates-shuffle && make test)
```

**386. Lexicographical Numbers**

```bash
(cd 0386-lexicographical-numbers/v1-sort-as-texts && make test)
(cd 0386-lexicographical-numbers/v2-recursion-over-the-digits && make test)
(cd 0386-lexicographical-numbers/v3-iterative-pre-order-walk && make test)
```

**387. First Unique Character in a String**

```bash
(cd 0387-first-unique-character-in-a-string/v1-first-equals-last && make test)
(cd 0387-first-unique-character-in-a-string/v2-counting-array && make test)
```

**389. Find the Difference**

```bash
(cd 0389-find-the-difference/v1-sort-both-texts && make test)
(cd 0389-find-the-difference/v2-count-the-letters && make test)
(cd 0389-find-the-difference/v3-xor-of-characters && make test)
```

**390. Elimination Game**

```bash
(cd 0390-elimination-game/v1-remove-them-really && make test)
(cd 0390-elimination-game/v2-track-only-the-first-number && make test)
```

**392. Is Subsequence**

```bash
(cd 0392-is-subsequence/v1-recursion && make test)
(cd 0392-is-subsequence/v2-two-pointers && make test)
(cd 0392-is-subsequence/v3-positions-of-each-letter && make test)
```

**394. Decode String**

```bash
(cd 0394-decode-string/v1-recursion && make test)
(cd 0394-decode-string/v2-two-stacks && make test)
```

**395. Longest Substring with At Least K Repeating Characters**

```bash
(cd 0395-longest-substring-with-at-least-k-repeating-characters/v1-divide-and-conquer-on-rare-letters && make test)
(cd 0395-longest-substring-with-at-least-k-repeating-characters/v2-sliding-window-per-distinct-count && make test)
```

**396. Rotate Function**

```bash
(cd 0396-rotate-function/v1-compute-every-rotation && make test)
(cd 0396-rotate-function/v2-update-from-the-previous-rotation && make test)
```

**399. Evaluate Division**

```bash
(cd 0399-evaluate-division/v1-weighted-union-find && make test)
(cd 0399-evaluate-division/v2-weighted-graph-dfs && make test)
```

**400. Nth Digit**

```bash
(cd 0400-nth-digit/v1-go-through-the-numbers && make test)
(cd 0400-nth-digit/v2-skip-blocks-of-equal-length && make test)
```

**401. Binary Watch**

```bash
(cd 0401-binary-watch/v1-choose-the-lamps && make test)
(cd 0401-binary-watch/v2-test-every-time && make test)
```

**402. Remove K Digits**

```bash
(cd 0402-remove-k-digits/v1-remove-one-digit-at-a-time && make test)
(cd 0402-remove-k-digits/v2-monotonic-increasing-stack && make test)
```

**403. Frog Jump**

```bash
(cd 0403-frog-jump/v1-plain-recursion && make test)
(cd 0403-frog-jump/v2-set-of-jump-lengths-per-stone && make test)
```

**404. Sum of Left Leaves**

```bash
(cd 0404-sum-of-left-leaves/v1-dfs-with-an-is-left-flag && make test)
(cd 0404-sum-of-left-leaves/v2-stack-of-nodes && make test)
```

**405. Convert a Number to Hexadecimal**

```bash
(cd 0405-convert-a-number-to-hexadecimal/v1-divide-by-16 && make test)
(cd 0405-convert-a-number-to-hexadecimal/v2-four-bits-per-digit && make test)
```

**406. Queue Reconstruction by Height**

```bash
(cd 0406-queue-reconstruction-by-height/v1-sort-tall-first-insert-at-k && make test)
(cd 0406-queue-reconstruction-by-height/v2-fill-the-free-places && make test)
```

**407. Trapping Rain Water II**

```bash
(cd 0407-trapping-rain-water-ii/v1-lower-the-level-until-stable && make test)
(cd 0407-trapping-rain-water-ii/v2-flood-from-the-lowest-border && make test)
```

**409. Longest Palindrome**

```bash
(cd 0409-longest-palindrome/v1-count-letters && make test)
(cd 0409-longest-palindrome/v2-set-of-open-letters && make test)
```

**410. Split Array Largest Sum**

```bash
(cd 0410-split-array-largest-sum/v1-dp-over-prefixes-and-pieces && make test)
(cd 0410-split-array-largest-sum/v2-binary-search-on-the-cap && make test)
```

**412. Fizz Buzz**

```bash
(cd 0412-fizz-buzz/v1-direct-checks && make test)
(cd 0412-fizz-buzz/v2-append-the-words && make test)
```

**413. Arithmetic Slices**

```bash
(cd 0413-arithmetic-slices/v1-extend-from-every-start && make test)
(cd 0413-arithmetic-slices/v2-run-length-dp && make test)
```

**414. Third Maximum Number**

```bash
(cd 0414-third-maximum-number/v1-sort && make test)
(cd 0414-third-maximum-number/v2-three-variables && make test)
```

**415. Add Strings**

```bash
(cd 0415-add-strings/v1-pad-with-zeros-first && make test)
(cd 0415-add-strings/v2-digit-by-digit-with-carry && make test)
```

**416. Partition Equal Subset Sum**

```bash
(cd 0416-partition-equal-subset-sum/v1-take-or-leave && make test)
(cd 0416-partition-equal-subset-sum/v2-0-1-knapsack-on-sums && make test)
```

**417. Pacific Atlantic Water Flow**

```bash
(cd 0417-pacific-atlantic-water-flow/v1-search-from-every-cell && make test)
(cd 0417-pacific-atlantic-water-flow/v2-reverse-bfs-from-both-oceans && make test)
```

**419. Battleships in a Board**

```bash
(cd 0419-battleships-in-a-board/v1-sink-each-ship && make test)
(cd 0419-battleships-in-a-board/v2-count-ship-heads && make test)
```

**420. Strong Password Checker**

```bash
(cd 0420-strong-password-checker/v1-delete-one-by-one-from-a-heap && make test)
(cd 0420-strong-password-checker/v2-combine-the-three-rules && make test)
```

**421. Maximum XOR of Two Numbers in an Array**

```bash
(cd 0421-maximum-xor-of-two-numbers-in-an-array/v1-compare-all-pairs && make test)
(cd 0421-maximum-xor-of-two-numbers-in-an-array/v2-bit-by-bit-with-a-set && make test)
(cd 0421-maximum-xor-of-two-numbers-in-an-array/v3-walk-against-the-bits && make test)
```

**424. Longest Repeating Character Replacement**

```bash
(cd 0424-longest-repeating-character-replacement/v1-extend-from-each-start && make test)
(cd 0424-longest-repeating-character-replacement/v2-sliding-window-with-max-count && make test)
```

**427. Construct Quad-Tree**

```bash
(cd 0427-construct-quad-tree/v1-test-each-square-first && make test)
(cd 0427-construct-quad-tree/v2-recursive-quadrants && make test)
```

**430. Flatten a Multilevel Doubly Linked List**

```bash
(cd 0430-flatten-a-multilevel-doubly-linked-list/v1-depth-first-with-a-stack && make test)
(cd 0430-flatten-a-multilevel-doubly-linked-list/v2-insert-child-lists-on-the-way && make test)
```

**432. All O`one Data Structure**

```bash
(cd 0432-all-oone-data-structure/v1-hash-map-with-a-scan && make test)
(cd 0432-all-oone-data-structure/v2-linked-list-of-count-buckets && make test)
```

**433. Minimum Genetic Mutation**

```bash
(cd 0433-minimum-genetic-mutation/v1-try-all-ways && make test)
(cd 0433-minimum-genetic-mutation/v2-bfs-over-gene-strings && make test)
```

**435. Non-overlapping Intervals**

```bash
(cd 0435-non-overlapping-intervals/v1-longest-chain-of-intervals && make test)
(cd 0435-non-overlapping-intervals/v2-greedy-by-end && make test)
```

**437. Path Sum III**

```bash
(cd 0437-path-sum-iii/v1-start-at-every-node && make test)
(cd 0437-path-sum-iii/v2-prefix-sums-on-the-path && make test)
```

**438. Find All Anagrams in a String**

```bash
(cd 0438-find-all-anagrams-in-a-string/v1-sort-each-part && make test)
(cd 0438-find-all-anagrams-in-a-string/v2-fixed-sliding-window-with-counts && make test)
```

**440. K-th Smallest in Lexicographical Order**

```bash
(cd 0440-k-th-smallest-in-lexicographical-order/v1-one-number-after-another && make test)
(cd 0440-k-th-smallest-in-lexicographical-order/v2-skip-whole-subtrees && make test)
```

**441. Arranging Coins**

```bash
(cd 0441-arranging-coins/v1-build-row-by-row && make test)
(cd 0441-arranging-coins/v2-binary-search && make test)
(cd 0441-arranging-coins/v3-solve-the-quadratic-equation && make test)
```

**442. Find All Duplicates in an Array**

```bash
(cd 0442-find-all-duplicates-in-an-array/v1-hash-set && make test)
(cd 0442-find-all-duplicates-in-an-array/v2-sign-marking-in-place && make test)
```

**443. String Compression**

```bash
(cd 0443-string-compression/v1-build-a-second-string && make test)
(cd 0443-string-compression/v2-read-write-pointers && make test)
```

**445. Add Two Numbers II**

```bash
(cd 0445-add-two-numbers-ii/v1-two-stacks && make test)
(cd 0445-add-two-numbers-ii/v2-reverse-the-lists && make test)
```

**448. Find All Numbers Disappeared in an Array**

```bash
(cd 0448-find-all-numbers-disappeared-in-an-array/v1-mark-the-numbers-in-a-table && make test)
(cd 0448-find-all-numbers-disappeared-in-an-array/v2-sign-marking-in-place && make test)
```

**450. Delete Node in a BST**

```bash
(cd 0450-delete-node-in-a-bst/v1-rebuild-from-the-values && make test)
(cd 0450-delete-node-in-a-bst/v2-recursive-delete-with-successor && make test)
```

**451. Sort Characters By Frequency**

```bash
(cd 0451-sort-characters-by-frequency/v1-sort-the-characters && make test)
(cd 0451-sort-characters-by-frequency/v2-bucket-sort-by-count && make test)
```

**452. Minimum Number of Arrows to Burst Balloons**

```bash
(cd 0452-minimum-number-of-arrows-to-burst-balloons/v1-shrink-the-common-part && make test)
(cd 0452-minimum-number-of-arrows-to-burst-balloons/v2-greedy-by-end-point && make test)
```

**453. Minimum Moves to Equal Array Elements**

```bash
(cd 0453-minimum-moves-to-equal-array-elements/v1-play-the-moves && make test)
(cd 0453-minimum-moves-to-equal-array-elements/v2-sort-and-add-differences && make test)
(cd 0453-minimum-moves-to-equal-array-elements/v3-lower-one-instead-of-raising-the-rest && make test)
```

**454. 4Sum II**

```bash
(cd 0454-4sum-ii/v1-try-every-tuple && make test)
(cd 0454-4sum-ii/v2-pair-sums-in-a-hash-map && make test)
```

**455. Assign Cookies**

```bash
(cd 0455-assign-cookies/v1-smallest-fitting-cookie-by-search && make test)
(cd 0455-assign-cookies/v2-sort-and-two-pointers && make test)
```

**456. 132 Pattern**

```bash
(cd 0456-132-pattern/v1-prefix-minimum-check-every-pair && make test)
(cd 0456-132-pattern/v2-monotonic-stack-from-the-right && make test)
```

**459. Repeated Substring Pattern**

```bash
(cd 0459-repeated-substring-pattern/v1-doubled-string-trick && make test)
(cd 0459-repeated-substring-pattern/v2-kmp-prefix-function && make test)
```

**460. LFU Cache**

```bash
(cd 0460-lfu-cache/v1-scan-for-the-victim && make test)
(cd 0460-lfu-cache/v2-frequency-buckets-with-doubly-linked-lists && make test)
```

**461. Hamming Distance**

```bash
(cd 0461-hamming-distance/v1-compare-the-last-bits && make test)
(cd 0461-hamming-distance/v2-xor-and-count-bits && make test)
```

**462. Minimum Moves to Equal Array Elements II**

```bash
(cd 0462-minimum-moves-to-equal-array-elements-ii/v1-sort-and-pair-the-ends && make test)
(cd 0462-minimum-moves-to-equal-array-elements-ii/v2-quickselect-the-median && make test)
```

**463. Island Perimeter**

```bash
(cd 0463-island-perimeter/v1-look-at-all-four-sides && make test)
(cd 0463-island-perimeter/v2-count-cells-and-shared-edges && make test)
```

**464. Can I Win**

```bash
(cd 0464-can-i-win/v1-plain-game-search && make test)
(cd 0464-can-i-win/v2-memory-per-set-of-used-numbers && make test)
```

**468. Validate IP Address**

```bash
(cd 0468-validate-ip-address/v1-regular-expressions && make test)
(cd 0468-validate-ip-address/v2-split-and-check-each-part && make test)
```

**470. Implement Rand10() Using Rand7()**

```bash
(cd 0470-implement-rand10-using-rand7/v1-half-and-fifth-separately && make test)
(cd 0470-implement-rand10-using-rand7/v2-two-calls-as-one-of-49 && make test)
```

**473. Matchsticks to Square**

```bash
(cd 0473-matchsticks-to-square/v1-try-a-side-for-each-stick && make test)
(cd 0473-matchsticks-to-square/v2-dp-over-used-sticks && make test)
```

**474. Ones and Zeroes**

```bash
(cd 0474-ones-and-zeroes/v1-memoized-choice && make test)
(cd 0474-ones-and-zeroes/v2-knapsack-with-two-limits && make test)
```

**475. Heaters**

```bash
(cd 0475-heaters/v1-check-every-heater-for-every-house && make test)
(cd 0475-heaters/v2-binary-search-per-house && make test)
(cd 0475-heaters/v3-sort-and-move-together && make test)
```

**480. Sliding Window Median**

```bash
(cd 0480-sliding-window-median/v1-sorted-window && make test)
(cd 0480-sliding-window-median/v2-two-balanced-halves && make test)
```

**485. Max Consecutive Ones**

```bash
(cd 0485-max-consecutive-ones/v1-count-from-each-index && make test)
(cd 0485-max-consecutive-ones/v2-running-count && make test)
```

**486. Predict the Winner**

```bash
(cd 0486-predict-the-winner/v1-play-out-all-games && make test)
(cd 0486-predict-the-winner/v2-best-score-difference && make test)
```

**488. Zuma Game**

```bash
(cd 0488-zuma-game/v1-depth-first-over-all-insertions && make test)
(cd 0488-zuma-game/v2-breadth-first-search-with-pruning && make test)
```

**493. Reverse Pairs**

```bash
(cd 0493-reverse-pairs/v1-all-pairs && make test)
(cd 0493-reverse-pairs/v2-fenwick-tree-over-sorted-values && make test)
(cd 0493-reverse-pairs/v3-merge-sort-with-counting && make test)
```

**494. Target Sum**

```bash
(cd 0494-target-sum/v1-try-both-signs && make test)
(cd 0494-target-sum/v2-map-of-reachable-sums && make test)
(cd 0494-target-sum/v3-subset-count-dp && make test)
```

**495. Teemo Attacking**

```bash
(cd 0495-teemo-attacking/v1-merge-intervals && make test)
(cd 0495-teemo-attacking/v2-add-the-time-until-the-next-attack && make test)
```

**496. Next Greater Element I**

```bash
(cd 0496-next-greater-element-i/v1-search-and-look-right && make test)
(cd 0496-next-greater-element-i/v2-monotonic-stack-hash-map && make test)
```

**498. Diagonal Traverse**

```bash
(cd 0498-diagonal-traverse/v1-group-cells-by-r-c && make test)
(cd 0498-diagonal-traverse/v2-walk-diagonal-by-diagonal && make test)
```

**502. IPO**

```bash
(cd 0502-ipo/v1-search-the-best-project-each-time && make test)
(cd 0502-ipo/v2-sort-by-capital-max-heap-of-profits && make test)
```

**503. Next Greater Element II**

```bash
(cd 0503-next-greater-element-ii/v1-walk-around-for-each-number && make test)
(cd 0503-next-greater-element-ii/v2-monotonic-stack-over-two-passes && make test)
```

**507. Perfect Number**

```bash
(cd 0507-perfect-number/v1-add-up-divisor-pairs && make test)
(cd 0507-perfect-number/v2-euclid-s-formula && make test)
```

**509. Fibonacci Number**

```bash
(cd 0509-fibonacci-number/v1-naive-recursion && make test)
(cd 0509-fibonacci-number/v2-two-rolling-values && make test)
```

**513. Find Bottom Left Tree Value**

```bash
(cd 0513-find-bottom-left-tree-value/v1-right-to-left-bfs && make test)
(cd 0513-find-bottom-left-tree-value/v2-depth-first-search && make test)
```

**515. Find Largest Value in Each Tree Row**

```bash
(cd 0515-find-largest-value-in-each-tree-row/v1-bfs-with-a-level-maximum && make test)
(cd 0515-find-largest-value-in-each-tree-row/v2-depth-first-search && make test)
```

**516. Longest Palindromic Subsequence**

```bash
(cd 0516-longest-palindromic-subsequence/v1-recursion-from-both-ends && make test)
(cd 0516-longest-palindromic-subsequence/v2-interval-dp && make test)
```

**518. Coin Change II**

```bash
(cd 0518-coin-change-ii/v1-recursion-over-the-coins && make test)
(cd 0518-coin-change-ii/v2-unbounded-knapsack-counting && make test)
```

**520. Detect Capital**

```bash
(cd 0520-detect-capital/v1-compare-with-the-second-letter && make test)
(cd 0520-detect-capital/v2-count-the-capitals && make test)
```

**523. Continuous Subarray Sum**

```bash
(cd 0523-continuous-subarray-sum/v1-test-all-parts && make test)
(cd 0523-continuous-subarray-sum/v2-prefix-remainders-in-a-hash-map && make test)
```

**525. Contiguous Array**

```bash
(cd 0525-contiguous-array/v1-test-all-parts && make test)
(cd 0525-contiguous-array/v2-earliest-index-of-each-balance && make test)
```

**526. Beautiful Arrangement**

```bash
(cd 0526-beautiful-arrangement/v1-backtracking-from-the-back && make test)
(cd 0526-beautiful-arrangement/v2-bit-mask-dp && make test)
```

**528. Random Pick with Weight**

```bash
(cd 0528-random-pick-with-weight/v1-subtract-weights-one-by-one && make test)
(cd 0528-random-pick-with-weight/v2-prefix-sums-and-binary-search && make test)
```

**529. Minesweeper**

```bash
(cd 0529-minesweeper/v1-bfs-with-a-queue && make test)
(cd 0529-minesweeper/v2-dfs-from-the-click && make test)
```

**530. Minimum Absolute Difference in BST**

```bash
(cd 0530-minimum-absolute-difference-in-bst/v1-compare-all-pairs && make test)
(cd 0530-minimum-absolute-difference-in-bst/v2-in-order-with-previous-value && make test)
```

**532. K-diff Pairs in an Array**

```bash
(cd 0532-k-diff-pairs-in-an-array/v1-sort-and-two-pointers && make test)
(cd 0532-k-diff-pairs-in-an-array/v2-look-up-the-partner && make test)
```

**535. Encode and Decode TinyURL**

```bash
(cd 0535-encode-and-decode-tinyurl/v1-random-codes && make test)
(cd 0535-encode-and-decode-tinyurl/v2-counter-in-base-62 && make test)
```

**538. Convert BST to Greater Tree**

```bash
(cd 0538-convert-bst-to-greater-tree/v1-collect-the-nodes-in-order && make test)
(cd 0538-convert-bst-to-greater-tree/v2-reverse-in-order-with-a-running-sum && make test)
```

**539. Minimum Time Difference**

```bash
(cd 0539-minimum-time-difference/v1-sort-the-times && make test)
(cd 0539-minimum-time-difference/v2-mark-the-minutes-of-the-day && make test)
```

**540. Single Element in a Sorted Array**

```bash
(cd 0540-single-element-in-a-sorted-array/v1-xor-everything && make test)
(cd 0540-single-element-in-a-sorted-array/v2-binary-search-on-pairs && make test)
```

**541. Reverse String II**

```bash
(cd 0541-reverse-string-ii/v1-build-the-result-piece-by-piece && make test)
(cd 0541-reverse-string-ii/v2-reverse-in-blocks && make test)
```

**542. 01 Matrix**

```bash
(cd 0542-01-matrix/v1-search-from-each-cell && make test)
(cd 0542-01-matrix/v2-bfs-from-all-zeros && make test)
(cd 0542-01-matrix/v3-two-sweeps && make test)
```

**543. Diameter of Binary Tree**

```bash
(cd 0543-diameter-of-binary-tree/v1-heights-for-every-node && make test)
(cd 0543-diameter-of-binary-tree/v2-heights-with-a-running-best && make test)
```

**546. Remove Boxes**

```bash
(cd 0546-remove-boxes/v1-try-every-removal && make test)
(cd 0546-remove-boxes/v2-interval-dp-with-a-carried-group && make test)
```

**547. Number of Provinces**

```bash
(cd 0547-number-of-provinces/v1-depth-first-search && make test)
(cd 0547-number-of-provinces/v2-union-find && make test)
```

**554. Brick Wall**

```bash
(cd 0554-brick-wall/v1-test-every-position && make test)
(cd 0554-brick-wall/v2-most-common-edge-position && make test)
```

**556. Next Greater Element III**

```bash
(cd 0556-next-greater-element-iii/v1-try-all-orders-of-the-digits && make test)
(cd 0556-next-greater-element-iii/v2-next-permutation-of-digits && make test)
```

**557. Reverse Words in a String III**

```bash
(cd 0557-reverse-words-in-a-string-iii/v1-split-and-join && make test)
(cd 0557-reverse-words-in-a-string-iii/v2-reverse-each-word && make test)
```

**559. Maximum Depth of N-ary Tree**

```bash
(cd 0559-maximum-depth-of-n-ary-tree/v1-recursive-depth && make test)
(cd 0559-maximum-depth-of-n-ary-tree/v2-level-by-level && make test)
```

**560. Subarray Sum Equals K**

```bash
(cd 0560-subarray-sum-equals-k/v1-extend-every-start && make test)
(cd 0560-subarray-sum-equals-k/v2-prefix-sums-hash-map && make test)
```

**561. Array Partition**

```bash
(cd 0561-array-partition/v1-sort-and-take-every-other && make test)
(cd 0561-array-partition/v2-count-the-values && make test)
```

**564. Find the Closest Palindrome**

```bash
(cd 0564-find-the-closest-palindrome/v1-walk-in-both-directions && make test)
(cd 0564-find-the-closest-palindrome/v2-five-candidates && make test)
```

**565. Array Nesting**

```bash
(cd 0565-array-nesting/v1-walk-from-every-start && make test)
(cd 0565-array-nesting/v2-walk-each-cycle-once && make test)
```

**566. Reshape the Matrix**

```bash
(cd 0566-reshape-the-matrix/v1-put-everything-into-one-row && make test)
(cd 0566-reshape-the-matrix/v2-row-major-index-mapping && make test)
```

**567. Permutation in String**

```bash
(cd 0567-permutation-in-string/v1-remove-found-letters && make test)
(cd 0567-permutation-in-string/v2-fixed-window-with-counts && make test)
```

**572. Subtree of Another Tree**

```bash
(cd 0572-subtree-of-another-tree/v1-same-tree-check-at-every-node && make test)
(cd 0572-subtree-of-another-tree/v2-search-in-the-text-of-the-tree && make test)
```

**581. Shortest Unsorted Continuous Subarray**

```bash
(cd 0581-shortest-unsorted-continuous-subarray/v1-compare-with-a-sorted-copy && make test)
(cd 0581-shortest-unsorted-continuous-subarray/v2-two-passes-with-running-max-and-min && make test)
```

**583. Delete Operation for Two Strings**

```bash
(cd 0583-delete-operation-for-two-strings/v1-table-of-deletions && make test)
(cd 0583-delete-operation-for-two-strings/v2-longest-common-subsequence && make test)
```

**589. N-ary Tree Preorder Traversal**

```bash
(cd 0589-n-ary-tree-preorder-traversal/v1-recursion && make test)
(cd 0589-n-ary-tree-preorder-traversal/v2-iterative-with-a-stack && make test)
```

**593. Valid Square**

```bash
(cd 0593-valid-square/v1-sort-the-points && make test)
(cd 0593-valid-square/v2-six-squared-distances && make test)
```

**594. Longest Harmonious Subsequence**

```bash
(cd 0594-longest-harmonious-subsequence/v1-try-each-number-as-the-smaller-one && make test)
(cd 0594-longest-harmonious-subsequence/v2-sort-and-slide-a-window && make test)
(cd 0594-longest-harmonious-subsequence/v3-count-pairs-of-adjacent-values && make test)
```

**605. Can Place Flowers**

```bash
(cd 0605-can-place-flowers/v1-count-the-gaps && make test)
(cd 0605-can-place-flowers/v2-greedy-left-to-right && make test)
```

**609. Find Duplicate File in System**

```bash
(cd 0609-find-duplicate-file-in-system/v1-compare-all-files && make test)
(cd 0609-find-duplicate-file-in-system/v2-group-paths-by-content && make test)
```

**611. Valid Triangle Number**

```bash
(cd 0611-valid-triangle-number/v1-test-all-triplets && make test)
(cd 0611-valid-triangle-number/v2-binary-search-for-the-third-side && make test)
(cd 0611-valid-triangle-number/v3-fix-the-longest-side && make test)
```

**617. Merge Two Binary Trees**

```bash
(cd 0617-merge-two-binary-trees/v1-recursive-overlay && make test)
(cd 0617-merge-two-binary-trees/v2-stack-of-pairs && make test)
```

**621. Task Scheduler**

```bash
(cd 0621-task-scheduler/v1-greedy-simulation-with-a-max-heap && make test)
(cd 0621-task-scheduler/v2-counting-formula && make test)
```

**622. Design Circular Queue**

```bash
(cd 0622-design-circular-queue/v1-linked-nodes && make test)
(cd 0622-design-circular-queue/v2-array-with-head-and-size && make test)
```

**628. Maximum Product of Three Numbers**

```bash
(cd 0628-maximum-product-of-three-numbers/v1-test-all-triples && make test)
(cd 0628-maximum-product-of-three-numbers/v2-sort-and-compare-two-candidates && make test)
(cd 0628-maximum-product-of-three-numbers/v3-track-top-three-and-bottom-two && make test)
```

**630. Course Schedule III**

```bash
(cd 0630-course-schedule-iii/v1-shortest-time-per-number-of-courses && make test)
(cd 0630-course-schedule-iii/v2-replace-the-longest-course && make test)
```

**632. Smallest Range Covering Elements from K Lists**

```bash
(cd 0632-smallest-range-covering-elements-from-k-lists/v1-merge-and-slide-a-window && make test)
(cd 0632-smallest-range-covering-elements-from-k-lists/v2-heap-with-one-element-per-list && make test)
```

**633. Sum of Square Numbers**

```bash
(cd 0633-sum-of-square-numbers/v1-check-the-prime-factors && make test)
(cd 0633-sum-of-square-numbers/v2-close-in-from-both-sides && make test)
```

**636. Exclusive Time of Functions**

```bash
(cd 0636-exclusive-time-of-functions/v1-subtract-the-time-of-the-children && make test)
(cd 0636-exclusive-time-of-functions/v2-stack-with-the-time-of-the-last-event && make test)
```

**637. Average of Levels in Binary Tree**

```bash
(cd 0637-average-of-levels-in-binary-tree/v1-level-order-bfs && make test)
(cd 0637-average-of-levels-in-binary-tree/v2-depth-first-search && make test)
```

**638. Shopping Offers**

```bash
(cd 0638-shopping-offers/v1-offers-one-after-another && make test)
(cd 0638-shopping-offers/v2-memoize-the-remaining-needs && make test)
```

**643. Maximum Average Subarray I**

```bash
(cd 0643-maximum-average-subarray-i/v1-sum-each-window-again && make test)
(cd 0643-maximum-average-subarray-i/v2-fixed-sliding-window && make test)
```

**645. Set Mismatch**

```bash
(cd 0645-set-mismatch/v1-count-each-number-by-a-search && make test)
(cd 0645-set-mismatch/v2-counting-array && make test)
(cd 0645-set-mismatch/v3-sums-and-squares && make test)
```

**647. Palindromic Substrings**

```bash
(cd 0647-palindromic-substrings/v1-table-of-all-substrings && make test)
(cd 0647-palindromic-substrings/v2-expand-around-centres && make test)
```

**649. Dota2 Senate**

```bash
(cd 0649-dota2-senate/v1-strike-out-the-next-opponent && make test)
(cd 0649-dota2-senate/v2-two-queues-by-turn-order && make test)
```

**650. 2 Keys Keyboard**

```bash
(cd 0650-2-keys-keyboard/v1-dynamic-programming-over-divisors && make test)
(cd 0650-2-keys-keyboard/v2-sum-of-prime-factors && make test)
```

**652. Find Duplicate Subtrees**

```bash
(cd 0652-find-duplicate-subtrees/v1-serialize-every-subtree && make test)
(cd 0652-find-duplicate-subtrees/v2-number-each-kind-of-subtree && make test)
```

**653. Two Sum IV - Input is a BST**

```bash
(cd 0653-two-sum-iv-input-is-a-bst/v1-search-the-partner-in-the-tree && make test)
(cd 0653-two-sum-iv-input-is-a-bst/v2-dfs-with-a-seen-set && make test)
```

**654. Maximum Binary Tree**

```bash
(cd 0654-maximum-binary-tree/v1-search-the-maximum-of-each-part && make test)
(cd 0654-maximum-binary-tree/v2-monotonic-stack && make test)
```

**657. Robot Return to Origin**

```bash
(cd 0657-robot-return-to-origin/v1-compare-letter-counts && make test)
(cd 0657-robot-return-to-origin/v2-follow-the-position && make test)
```

**658. Find K Closest Elements**

```bash
(cd 0658-find-k-closest-elements/v1-sort-by-distance && make test)
(cd 0658-find-k-closest-elements/v2-shrink-from-both-ends && make test)
(cd 0658-find-k-closest-elements/v3-binary-search-on-the-window-start && make test)
```

**662. Maximum Width of Binary Tree**

```bash
(cd 0662-maximum-width-of-binary-tree/v1-bfs-with-position-indices && make test)
(cd 0662-maximum-width-of-binary-tree/v2-first-position-of-each-level && make test)
```

**664. Strange Printer**

```bash
(cd 0664-strange-printer/v1-recursion-without-a-table && make test)
(cd 0664-strange-printer/v2-interval-dp && make test)
```

**668. Kth Smallest Number in Multiplication Table**

```bash
(cd 0668-kth-smallest-number-in-multiplication-table/v1-merge-the-rows && make test)
(cd 0668-kth-smallest-number-in-multiplication-table/v2-search-the-value && make test)
```

**669. Trim a Binary Search Tree**

```bash
(cd 0669-trim-a-binary-search-tree/v1-recursive-trimming && make test)
(cd 0669-trim-a-binary-search-tree/v2-two-walks-without-recursion && make test)
```

**670. Maximum Swap**

```bash
(cd 0670-maximum-swap/v1-try-all-swaps && make test)
(cd 0670-maximum-swap/v2-last-position-of-each-digit && make test)
```

**673. Number of Longest Increasing Subsequence**

```bash
(cd 0673-number-of-longest-increasing-subsequence/v1-try-all-subsequences && make test)
(cd 0673-number-of-longest-increasing-subsequence/v2-length-and-count-dp && make test)
```

**674. Longest Continuous Increasing Subsequence**

```bash
(cd 0674-longest-continuous-increasing-subsequence/v1-extend-from-every-start && make test)
(cd 0674-longest-continuous-increasing-subsequence/v2-running-length && make test)
```

**678. Valid Parenthesis String**

```bash
(cd 0678-valid-parenthesis-string/v1-all-possible-balances && make test)
(cd 0678-valid-parenthesis-string/v2-range-of-open-counts && make test)
```

**679. 24 Game**

```bash
(cd 0679-24-game/v1-sets-of-values-for-each-subset && make test)
(cd 0679-24-game/v2-combine-two-numbers-at-a-time && make test)
```

**680. Valid Palindrome II**

```bash
(cd 0680-valid-palindrome-ii/v1-delete-each-letter-once && make test)
(cd 0680-valid-palindrome-ii/v2-two-pointers-with-one-skip && make test)
```

**682. Baseball Game**

```bash
(cd 0682-baseball-game/v1-score-stack && make test)
(cd 0682-baseball-game/v2-array-with-a-pointer && make test)
```

**684. Redundant Connection**

```bash
(cd 0684-redundant-connection/v1-search-a-way-before-each-edge && make test)
(cd 0684-redundant-connection/v2-union-find && make test)
```

**686. Repeated String Match**

```bash
(cd 0686-repeated-string-match/v1-repeat-and-search && make test)
(cd 0686-repeated-string-match/v2-kmp-on-a-circular-text && make test)
```

**687. Longest Univalue Path**

```bash
(cd 0687-longest-univalue-path/v1-measure-at-every-node && make test)
(cd 0687-longest-univalue-path/v2-dfs-returning-arm-lengths && make test)
```

**689. Maximum Sum of 3 Non-Overlapping Subarrays**

```bash
(cd 0689-maximum-sum-of-3-non-overlapping-subarrays/v1-best-window-on-the-left-and-right && make test)
(cd 0689-maximum-sum-of-3-non-overlapping-subarrays/v2-three-windows-side-by-side && make test)
```

**690. Employee Importance**

```bash
(cd 0690-employee-importance/v1-search-the-list-every-time && make test)
(cd 0690-employee-importance/v2-map-and-queue && make test)
```

**692. Top K Frequent Words**

```bash
(cd 0692-top-k-frequent-words/v1-sort-all-words && make test)
(cd 0692-top-k-frequent-words/v2-counting-bounded-heap && make test)
```

**695. Max Area of Island**

```bash
(cd 0695-max-area-of-island/v1-breadth-first-search && make test)
(cd 0695-max-area-of-island/v2-dfs-flood-fill && make test)
```

**696. Count Binary Substrings**

```bash
(cd 0696-count-binary-substrings/v1-expand-around-every-border && make test)
(cd 0696-count-binary-substrings/v2-compare-neighbouring-runs && make test)
```

**697. Degree of an Array**

```bash
(cd 0697-degree-of-an-array/v1-measure-every-subarray && make test)
(cd 0697-degree-of-an-array/v2-first-index-and-count-per-value && make test)
```

**698. Partition to K Equal Sum Subsets**

```bash
(cd 0698-partition-to-k-equal-sum-subsets/v1-backtracking-into-k-buckets && make test)
(cd 0698-partition-to-k-equal-sum-subsets/v2-bitmask-dp && make test)
```

**700. Search in a Binary Search Tree**

```bash
(cd 0700-search-in-a-binary-search-tree/v1-recursion && make test)
(cd 0700-search-in-a-binary-search-tree/v2-iterative-descent && make test)
```

**701. Insert into a Binary Search Tree**

```bash
(cd 0701-insert-into-a-binary-search-tree/v1-recursion && make test)
(cd 0701-insert-into-a-binary-search-tree/v2-iterative-descent && make test)
```

**703. Kth Largest Element in a Stream**

```bash
(cd 0703-kth-largest-element-in-a-stream/v1-sorted-list && make test)
(cd 0703-kth-largest-element-in-a-stream/v2-min-heap-of-size-k && make test)
```

**704. Binary Search**

```bash
(cd 0704-binary-search/v1-linear-search && make test)
(cd 0704-binary-search/v2-classic-binary-search && make test)
```

**705. Design HashSet**

```bash
(cd 0705-design-hashset/v1-unsorted-list && make test)
(cd 0705-design-hashset/v2-separate-chaining-with-resizing && make test)
(cd 0705-design-hashset/v3-one-bit-per-possible-key && make test)
```

**706. Design HashMap**

```bash
(cd 0706-design-hashmap/v1-array-with-all-keys && make test)
(cd 0706-design-hashmap/v2-separate-chaining-with-resizing && make test)
```

**707. Design Linked List**

```bash
(cd 0707-design-linked-list/v1-singly-linked && make test)
(cd 0707-design-linked-list/v2-doubly-linked-with-sentinels && make test)
```

**709. To Lower Case**

```bash
(cd 0709-to-lower-case/v1-search-in-the-alphabet && make test)
(cd 0709-to-lower-case/v2-character-arithmetic && make test)
```

**712. Minimum ASCII Delete Sum for Two Strings**

```bash
(cd 0712-minimum-ascii-delete-sum-for-two-strings/v1-keep-the-most-valuable-common-part && make test)
(cd 0712-minimum-ascii-delete-sum-for-two-strings/v2-dp-over-suffixes && make test)
```

**713. Subarray Product Less Than K**

```bash
(cd 0713-subarray-product-less-than-k/v1-extend-from-each-start && make test)
(cd 0713-subarray-product-less-than-k/v2-sliding-window-on-the-product && make test)
```

**714. Best Time to Buy and Sell Stock with Transaction Fee**

```bash
(cd 0714-best-time-to-buy-and-sell-stock-with-transaction-fee/v1-table-over-sale-days && make test)
(cd 0714-best-time-to-buy-and-sell-stock-with-transaction-fee/v2-two-state-machine && make test)
```

**715. Range Module**

```bash
(cd 0715-range-module/v1-list-of-ranges && make test)
(cd 0715-range-module/v2-disjoint-ranges-in-a-sorted-array && make test)
```

**717. 1-bit and 2-bit Characters**

```bash
(cd 0717-1-bit-and-2-bit-characters/v1-count-the-ones-at-the-end && make test)
(cd 0717-1-bit-and-2-bit-characters/v2-jump-over-the-characters && make test)
```

**718. Maximum Length of Repeated Subarray**

```bash
(cd 0718-maximum-length-of-repeated-subarray/v1-dp-over-end-positions && make test)
(cd 0718-maximum-length-of-repeated-subarray/v2-binary-search-with-rolling-hash && make test)
```

**719. Find K-th Smallest Pair Distance**

```bash
(cd 0719-find-k-th-smallest-pair-distance/v1-count-every-distance && make test)
(cd 0719-find-k-th-smallest-pair-distance/v2-search-the-distance-count-pairs && make test)
```

**721. Accounts Merge**

```bash
(cd 0721-accounts-merge/v1-dfs-on-the-email-graph && make test)
(cd 0721-accounts-merge/v2-union-find-on-accounts && make test)
```

**724. Find Pivot Index**

```bash
(cd 0724-find-pivot-index/v1-sum-both-sides-each-time && make test)
(cd 0724-find-pivot-index/v2-total-minus-running-left-sum && make test)
```

**725. Split Linked List in Parts**

```bash
(cd 0725-split-linked-list-in-parts/v1-nodes-in-an-array && make test)
(cd 0725-split-linked-list-in-parts/v2-divide-the-length && make test)
```

**726. Number of Atoms**

```bash
(cd 0726-number-of-atoms/v1-recursive-descent && make test)
(cd 0726-number-of-atoms/v2-read-from-right-to-left && make test)
```

**729. My Calendar I**

```bash
(cd 0729-my-calendar-i/v1-check-all-bookings && make test)
(cd 0729-my-calendar-i/v2-neighbours-in-a-sorted-array && make test)
```

**733. Flood Fill**

```bash
(cd 0733-flood-fill/v1-recursion && make test)
(cd 0733-flood-fill/v2-iterative-dfs && make test)
```

**735. Asteroid Collision**

```bash
(cd 0735-asteroid-collision/v1-search-the-next-collision && make test)
(cd 0735-asteroid-collision/v2-stack-of-survivors && make test)
```

**736. Parse Lisp Expression**

```bash
(cd 0736-parse-lisp-expression/v1-cut-into-parts-with-a-chain-of-scopes && make test)
(cd 0736-parse-lisp-expression/v2-one-stack-of-values-per-variable && make test)
```

**739. Daily Temperatures**

```bash
(cd 0739-daily-temperatures/v1-look-ahead-from-each-day && make test)
(cd 0739-daily-temperatures/v2-monotonic-stack && make test)
```

**740. Delete and Earn**

```bash
(cd 0740-delete-and-earn/v1-take-or-skip-each-value-recursively && make test)
(cd 0740-delete-and-earn/v2-house-robber-over-values && make test)
```

**741. Cherry Pickup**

```bash
(cd 0741-cherry-pickup/v1-memoized-recursion-over-both-walkers && make test)
(cd 0741-cherry-pickup/v2-two-walkers-at-once && make test)
```

**743. Network Delay Time**

```bash
(cd 0743-network-delay-time/v1-improve-in-rounds && make test)
(cd 0743-network-delay-time/v2-dijkstra-with-a-heap && make test)
```

**744. Find Smallest Letter Greater Than Target**

```bash
(cd 0744-find-smallest-letter-greater-than-target/v1-linear-search && make test)
(cd 0744-find-smallest-letter-greater-than-target/v2-upper-bound-binary-search && make test)
```

**746. Min Cost Climbing Stairs**

```bash
(cd 0746-min-cost-climbing-stairs/v1-recursion && make test)
(cd 0746-min-cost-climbing-stairs/v2-table && make test)
(cd 0746-min-cost-climbing-stairs/v3-two-rolling-values && make test)
```

**747. Largest Number At Least Twice of Others**

```bash
(cd 0747-largest-number-at-least-twice-of-others/v1-test-each-number && make test)
(cd 0747-largest-number-at-least-twice-of-others/v2-track-the-top-two && make test)
```

**749. Contain Virus**

```bash
(cd 0749-contain-virus/v1-regions-as-sets-of-a-union-find && make test)
(cd 0749-contain-virus/v2-simulate-day-by-day && make test)
```

**752. Open the Lock**

```bash
(cd 0752-open-the-lock/v1-bfs-over-combinations && make test)
(cd 0752-open-the-lock/v2-search-from-both-ends && make test)
```

**754. Reach a Number**

```bash
(cd 0754-reach-a-number/v1-add-moves-one-by-one && make test)
(cd 0754-reach-a-number/v2-parity-of-the-overshoot && make test)
```

**757. Set Intersection Size At Least Two**

```bash
(cd 0757-set-intersection-size-at-least-two/v1-go-backwards-by-start && make test)
(cd 0757-set-intersection-size-at-least-two/v2-remember-the-two-largest-points && make test)
```

**761. Special Binary String**

```bash
(cd 0761-special-binary-string/v1-explore-all-swaps && make test)
(cd 0761-special-binary-string/v2-recursively-sort-the-blocks && make test)
```

**763. Partition Labels**

```bash
(cd 0763-partition-labels/v1-merge-the-areas-of-the-letters && make test)
(cd 0763-partition-labels/v2-last-occurrence-greedy && make test)
```

**765. Couples Holding Hands**

```bash
(cd 0765-couples-holding-hands/v1-union-find-over-couples && make test)
(cd 0765-couples-holding-hands/v2-swap-the-partner-next-to-you && make test)
```

**766. Toeplitz Matrix**

```bash
(cd 0766-toeplitz-matrix/v1-one-value-per-diagonal && make test)
(cd 0766-toeplitz-matrix/v2-compare-with-the-upper-left-neighbour && make test)
```

**767. Reorganize String**

```bash
(cd 0767-reorganize-string/v1-heap-of-letters && make test)
(cd 0767-reorganize-string/v2-fill-even-slots-then-odd && make test)
```

**768. Max Chunks To Make Sorted II**

```bash
(cd 0768-max-chunks-to-make-sorted-ii/v1-compare-with-the-sorted-array && make test)
(cd 0768-max-chunks-to-make-sorted-ii/v2-maximum-on-the-left-minimum-on-the-right && make test)
(cd 0768-max-chunks-to-make-sorted-ii/v3-stack-of-chunk-maxima && make test)
```

**769. Max Chunks To Make Sorted**

```bash
(cd 0769-max-chunks-to-make-sorted/v1-monotonic-stack-of-chunk-maxima && make test)
(cd 0769-max-chunks-to-make-sorted/v2-maximum-equals-index && make test)
```

**771. Jewels and Stones**

```bash
(cd 0771-jewels-and-stones/v1-search-each-stone-among-the-jewels && make test)
(cd 0771-jewels-and-stones/v2-lookup-table && make test)
```

**773. Sliding Puzzle**

```bash
(cd 0773-sliding-puzzle/v1-iterative-deepening-with-a-lower-bound && make test)
(cd 0773-sliding-puzzle/v2-bfs-over-boards-as-text && make test)
```

**778. Swim in Rising Water**

```bash
(cd 0778-swim-in-rising-water/v1-try-every-water-level && make test)
(cd 0778-swim-in-rising-water/v2-join-cells-as-the-water-rises && make test)
(cd 0778-swim-in-rising-water/v3-min-heap-on-path-maximum && make test)
```

**779. K-th Symbol in Grammar**

```bash
(cd 0779-k-th-symbol-in-grammar/v1-recursion-on-the-parent && make test)
(cd 0779-k-th-symbol-in-grammar/v2-parity-of-the-bits-of-k-1 && make test)
```

**780. Reaching Points**

```bash
(cd 0780-reaching-points/v1-search-forwards && make test)
(cd 0780-reaching-points/v2-subtract-one-step-at-a-time && make test)
(cd 0780-reaching-points/v3-go-backwards-with-modulo && make test)
```

**781. Rabbits in Forest**

```bash
(cd 0781-rabbits-in-forest/v1-sort-and-cut-into-groups && make test)
(cd 0781-rabbits-in-forest/v2-groups-of-equal-answers && make test)
```

**783. Minimum Distance Between BST Nodes**

```bash
(cd 0783-minimum-distance-between-bst-nodes/v1-sorted-list && make test)
(cd 0783-minimum-distance-between-bst-nodes/v2-in-order-with-previous-value && make test)
```

**784. Letter Case Permutation**

```bash
(cd 0784-letter-case-permutation/v1-grow-a-list && make test)
(cd 0784-letter-case-permutation/v2-backtracking-over-the-letters && make test)
```

**785. Is Graph Bipartite?**

```bash
(cd 0785-is-graph-bipartite/v1-union-find && make test)
(cd 0785-is-graph-bipartite/v2-bfs-two-colouring && make test)
```

**787. Cheapest Flights Within K Stops**

```bash
(cd 0787-cheapest-flights-within-k-stops/v1-follow-all-routes && make test)
(cd 0787-cheapest-flights-within-k-stops/v2-bellman-ford-with-k-1-rounds && make test)
```

**788. Rotated Digits**

```bash
(cd 0788-rotated-digits/v1-check-every-number && make test)
(cd 0788-rotated-digits/v2-reuse-the-result-without-the-last-digit && make test)
```

**790. Domino and Tromino Tiling**

```bash
(cd 0790-domino-and-tromino-tiling/v1-full-and-partial-boards && make test)
(cd 0790-domino-and-tromino-tiling/v2-linear-recurrence && make test)
```

**792. Number of Matching Subsequences**

```bash
(cd 0792-number-of-matching-subsequences/v1-scan-s-for-each-word && make test)
(cd 0792-number-of-matching-subsequences/v2-binary-search-in-letter-positions && make test)
(cd 0792-number-of-matching-subsequences/v3-words-waiting-for-a-letter && make test)
```

**795. Number of Subarrays with Bounded Maximum**

```bash
(cd 0795-number-of-subarrays-with-bounded-maximum/v1-all-subarrays && make test)
(cd 0795-number-of-subarrays-with-bounded-maximum/v2-difference-of-two-counts && make test)
(cd 0795-number-of-subarrays-with-bounded-maximum/v3-two-positions-decide && make test)
```

**796. Rotate String**

```bash
(cd 0796-rotate-string/v1-try-every-shift && make test)
(cd 0796-rotate-string/v2-kmp-in-the-doubled-string && make test)
```

**797. All Paths From Source to Target**

```bash
(cd 0797-all-paths-from-source-to-target/v1-dfs-with-backtracking && make test)
(cd 0797-all-paths-from-source-to-target/v2-queue-of-paths && make test)
```

**799. Champagne Tower**

```bash
(cd 0799-champagne-tower/v1-ask-the-glasses-above && make test)
(cd 0799-champagne-tower/v2-pour-row-by-row && make test)
```

**801. Minimum Swaps To Make Sequences Increasing**

```bash
(cd 0801-minimum-swaps-to-make-sequences-increasing/v1-try-both-choices && make test)
(cd 0801-minimum-swaps-to-make-sequences-increasing/v2-swapped-or-not && make test)
```

**802. Find Eventual Safe States**

```bash
(cd 0802-find-eventual-safe-states/v1-peel-from-the-end && make test)
(cd 0802-find-eventual-safe-states/v2-dfs-with-three-colours && make test)
```

**805. Split Array With Same Average**

```bash
(cd 0805-split-array-with-same-average/v1-meet-in-the-middle && make test)
(cd 0805-split-array-with-same-average/v2-subset-sums-with-their-sizes && make test)
```

**811. Subdomain Visit Count**

```bash
(cd 0811-subdomain-visit-count/v1-trie-from-right-to-left && make test)
(cd 0811-subdomain-visit-count/v2-count-every-suffix && make test)
```

**813. Largest Sum of Averages**

```bash
(cd 0813-largest-sum-of-averages/v1-try-all-splits && make test)
(cd 0813-largest-sum-of-averages/v2-one-more-part-per-round && make test)
```

**814. Binary Tree Pruning**

```bash
(cd 0814-binary-tree-pruning/v1-search-for-a-1-at-each-node && make test)
(cd 0814-binary-tree-pruning/v2-prune-from-below && make test)
```

**815. Bus Routes**

```bash
(cd 0815-bus-routes/v1-relax-the-cost-of-every-stop && make test)
(cd 0815-bus-routes/v2-bfs-over-buses && make test)
```

**819. Most Common Word**

```bash
(cd 0819-most-common-word/v1-compare-all-words && make test)
(cd 0819-most-common-word/v2-count-while-reading && make test)
```

**821. Shortest Distance to a Character**

```bash
(cd 0821-shortest-distance-to-a-character/v1-search-from-each-index && make test)
(cd 0821-shortest-distance-to-a-character/v2-two-passes && make test)
```

**826. Most Profit Assigning Work**

```bash
(cd 0826-most-profit-assigning-work/v1-sort-jobs-and-workers && make test)
(cd 0826-most-profit-assigning-work/v2-best-profit-for-each-ability && make test)
```

**827. Making A Large Island**

```bash
(cd 0827-making-a-large-island/v1-flip-each-zero-and-flood && make test)
(cd 0827-making-a-large-island/v2-label-islands-then-test-each-zero && make test)
```

**829. Consecutive Numbers Sum**

```bash
(cd 0829-consecutive-numbers-sum/v1-try-every-length && make test)
(cd 0829-consecutive-numbers-sum/v2-count-odd-divisors && make test)
```

**832. Flipping an Image**

```bash
(cd 0832-flipping-an-image/v1-new-matrix && make test)
(cd 0832-flipping-an-image/v2-swap-and-invert-together && make test)
```

**834. Sum of Distances in Tree**

```bash
(cd 0834-sum-of-distances-in-tree/v1-search-from-every-node && make test)
(cd 0834-sum-of-distances-in-tree/v2-move-the-root && make test)
```

**835. Image Overlap**

```bash
(cd 0835-image-overlap/v1-move-cell-by-cell && make test)
(cd 0835-image-overlap/v2-count-the-difference-vectors && make test)
(cd 0835-image-overlap/v3-rows-as-bitmasks && make test)
```

**836. Rectangle Overlap**

```bash
(cd 0836-rectangle-overlap/v1-compute-the-common-rectangle && make test)
(cd 0836-rectangle-overlap/v2-overlap-in-both-directions && make test)
```

**837. New 21 Game**

```bash
(cd 0837-new-21-game/v1-average-over-all-draws && make test)
(cd 0837-new-21-game/v2-sum-of-the-last-probabilities && make test)
```

**838. Push Dominoes**

```bash
(cd 0838-push-dominoes/v1-second-by-second && make test)
(cd 0838-push-dominoes/v2-fill-between-two-pushes && make test)
```

**840. Magic Squares In Grid**

```bash
(cd 0840-magic-squares-in-grid/v1-check-the-definition && make test)
(cd 0840-magic-squares-in-grid/v2-known-ring-around-the-5 && make test)
```

**841. Keys and Rooms**

```bash
(cd 0841-keys-and-rooms/v1-open-doors-until-nothing-changes && make test)
(cd 0841-keys-and-rooms/v2-dfs-from-room-0 && make test)
```

**843. Guess the Word**

```bash
(cd 0843-guess-the-word/v1-guess-the-first-candidate && make test)
(cd 0843-guess-the-word/v2-minimax-guess && make test)
```

**844. Backspace String Compare**

```bash
(cd 0844-backspace-string-compare/v1-build-both-results && make test)
(cd 0844-backspace-string-compare/v2-backward-two-pointers && make test)
```

**845. Longest Mountain in Array**

```bash
(cd 0845-longest-mountain-in-array/v1-lengths-of-both-slopes && make test)
(cd 0845-longest-mountain-in-array/v2-climb-and-descend && make test)
```

**846. Hand of Straights**

```bash
(cd 0846-hand-of-straights/v1-take-the-smallest-card-from-a-heap && make test)
(cd 0846-hand-of-straights/v2-sort-counts && make test)
```

**849. Maximize Distance to Closest Person**

```bash
(cd 0849-maximize-distance-to-closest-person/v1-distance-from-both-sides && make test)
(cd 0849-maximize-distance-to-closest-person/v2-measure-the-gaps && make test)
```

**851. Loud and Rich**

```bash
(cd 0851-loud-and-rich/v1-topological-order && make test)
(cd 0851-loud-and-rich/v2-memoized-dfs-to-richer-people && make test)
```

**852. Peak Index in a Mountain Array**

```bash
(cd 0852-peak-index-in-a-mountain-array/v1-walk-up-the-mountain && make test)
(cd 0852-peak-index-in-a-mountain-array/v2-binary-search-on-the-slope && make test)
```

**853. Car Fleet**

```bash
(cd 0853-car-fleet/v1-count-slower-cars-ahead && make test)
(cd 0853-car-fleet/v2-sort-by-position-compare-arrival-times && make test)
```

**855. Exam Room**

```bash
(cd 0855-exam-room/v1-scan-the-sorted-students && make test)
(cd 0855-exam-room/v2-gaps-in-a-heap && make test)
```

**857. Minimum Cost to Hire K Workers**

```bash
(cd 0857-minimum-cost-to-hire-k-workers/v1-try-every-worker-as-the-rate && make test)
(cd 0857-minimum-cost-to-hire-k-workers/v2-sort-by-wage-ratio-heap-of-qualities && make test)
```

**859. Buddy Strings**

```bash
(cd 0859-buddy-strings/v1-try-every-swap && make test)
(cd 0859-buddy-strings/v2-look-at-the-differences && make test)
```

**860. Lemonade Change**

```bash
(cd 0860-lemonade-change/v1-try-both-kinds-of-change && make test)
(cd 0860-lemonade-change/v2-keep-the-fives && make test)
```

**862. Shortest Subarray with Sum at Least K**

```bash
(cd 0862-shortest-subarray-with-sum-at-least-k/v1-sum-from-every-start && make test)
(cd 0862-shortest-subarray-with-sum-at-least-k/v2-monotonic-deque-of-prefix-sums && make test)
```

**863. All Nodes Distance K in Binary Tree**

```bash
(cd 0863-all-nodes-distance-k-in-binary-tree/v1-recursion-with-distances && make test)
(cd 0863-all-nodes-distance-k-in-binary-tree/v2-parent-map-bfs && make test)
```

**864. Shortest Path to Get All Keys**

```bash
(cd 0864-shortest-path-to-get-all-keys/v1-orders-of-the-keys && make test)
(cd 0864-shortest-path-to-get-all-keys/v2-bfs-over-position-and-keys && make test)
```

**867. Transpose Matrix**

```bash
(cd 0867-transpose-matrix/v1-block-by-block && make test)
(cd 0867-transpose-matrix/v2-swap-row-and-column && make test)
```

**868. Binary Gap**

```bash
(cd 0868-binary-gap/v1-check-every-bit && make test)
(cd 0868-binary-gap/v2-jump-from-one-bit-to-the-next && make test)
```

**869. Reordered Power of 2**

```bash
(cd 0869-reordered-power-of-2/v1-try-all-orders && make test)
(cd 0869-reordered-power-of-2/v2-compare-digit-counts && make test)
```

**870. Advantage Shuffle**

```bash
(cd 0870-advantage-shuffle/v1-smallest-winner-from-a-sorted-array && make test)
(cd 0870-advantage-shuffle/v2-strongest-against-strongest && make test)
```

**871. Minimum Number of Refueling Stops**

```bash
(cd 0871-minimum-number-of-refueling-stops/v1-dp-over-the-number-of-stops && make test)
(cd 0871-minimum-number-of-refueling-stops/v2-refuel-in-hindsight && make test)
```

**872. Leaf-Similar Trees**

```bash
(cd 0872-leaf-similar-trees/v1-collect-leaf-sequences && make test)
(cd 0872-leaf-similar-trees/v2-compare-leaf-by-leaf && make test)
```

**873. Length of Longest Fibonacci Subsequence**

```bash
(cd 0873-length-of-longest-fibonacci-subsequence/v1-follow-every-starting-pair && make test)
(cd 0873-length-of-longest-fibonacci-subsequence/v2-dp-over-the-last-two-elements && make test)
```

**874. Walking Robot Simulation**

```bash
(cd 0874-walking-robot-simulation/v1-sorted-obstacles-per-line && make test)
(cd 0874-walking-robot-simulation/v2-set-of-obstacles && make test)
```

**875. Koko Eating Bananas**

```bash
(cd 0875-koko-eating-bananas/v1-try-every-speed && make test)
(cd 0875-koko-eating-bananas/v2-binary-search-on-the-answer && make test)
```

**876. Middle of the Linked List**

```bash
(cd 0876-middle-of-the-linked-list/v1-count-first && make test)
(cd 0876-middle-of-the-linked-list/v2-slow-and-fast-pointers && make test)
```

**877. Stone Game**

```bash
(cd 0877-stone-game/v1-best-difference-per-interval && make test)
(cd 0877-stone-game/v2-the-first-player-chooses-the-color && make test)
```

**881. Boats to Save People**

```bash
(cd 0881-boats-to-save-people/v1-sort-two-pointers && make test)
(cd 0881-boats-to-save-people/v2-count-the-weights && make test)
```

**885. Spiral Matrix III**

```bash
(cd 0885-spiral-matrix-iii/v1-number-the-cells-by-a-formula && make test)
(cd 0885-spiral-matrix-iii/v2-walk-the-full-spiral && make test)
```

**886. Possible Bipartition**

```bash
(cd 0886-possible-bipartition/v1-colour-the-graph-with-bfs && make test)
(cd 0886-possible-bipartition/v2-union-the-enemies-of-a-person && make test)
```

**887. Super Egg Drop**

```bash
(cd 0887-super-egg-drop/v1-moves-for-each-number-of-floors && make test)
(cd 0887-super-egg-drop/v2-floors-that-m-moves-can-cover && make test)
```

**888. Fair Candy Swap**

```bash
(cd 0888-fair-candy-swap/v1-try-all-pairs && make test)
(cd 0888-fair-candy-swap/v2-look-up-the-needed-partner && make test)
```

**889. Construct Binary Tree from Preorder and Postorder Traversal**

```bash
(cd 0889-construct-binary-tree-from-preorder-and-postorder-traversal/v1-search-each-time && make test)
(cd 0889-construct-binary-tree-from-preorder-and-postorder-traversal/v2-map-of-positions && make test)
```

**894. All Possible Full Binary Trees**

```bash
(cd 0894-all-possible-full-binary-trees/v1-plain-recursion && make test)
(cd 0894-all-possible-full-binary-trees/v2-build-from-smaller-sizes && make test)
```

**895. Maximum Frequency Stack**

```bash
(cd 0895-maximum-frequency-stack/v1-heap-of-frequency-time && make test)
(cd 0895-maximum-frequency-stack/v2-a-stack-for-every-frequency && make test)
```

**896. Monotonic Array**

```bash
(cd 0896-monotonic-array/v1-compare-with-the-overall-direction && make test)
(cd 0896-monotonic-array/v2-rule-out-both-directions && make test)
```

**898. Bitwise ORs of Subarrays**

```bash
(cd 0898-bitwise-ors-of-subarrays/v1-all-subarrays && make test)
(cd 0898-bitwise-ors-of-subarrays/v2-values-ending-here && make test)
```

**901. Online Stock Span**

```bash
(cd 0901-online-stock-span/v1-look-back-day-by-day && make test)
(cd 0901-online-stock-span/v2-monotonic-stack-with-spans && make test)
```

**904. Fruit Into Baskets**

```bash
(cd 0904-fruit-into-baskets/v1-start-at-every-tree && make test)
(cd 0904-fruit-into-baskets/v2-window-with-two-types && make test)
```

**905. Sort Array By Parity**

```bash
(cd 0905-sort-array-by-parity/v1-two-passes-into-a-new-array && make test)
(cd 0905-sort-array-by-parity/v2-swap-even-numbers-forward && make test)
```

**907. Sum of Subarray Minimums**

```bash
(cd 0907-sum-of-subarray-minimums/v1-running-minimum-from-every-start && make test)
(cd 0907-sum-of-subarray-minimums/v2-monotonic-stack-of-contributions && make test)
```

**909. Snakes and Ladders**

```bash
(cd 0909-snakes-and-ladders/v1-update-until-nothing-changes && make test)
(cd 0909-snakes-and-ladders/v2-bfs-over-squares && make test)
```

**912. Sort an Array**

```bash
(cd 0912-sort-an-array/v1-heap-sort-in-place && make test)
(cd 0912-sort-an-array/v2-merge-sort && make test)
```

**916. Word Subsets**

```bash
(cd 0916-word-subsets/v1-test-every-pair && make test)
(cd 0916-word-subsets/v2-combine-all-requirements && make test)
```

**917. Reverse Only Letters**

```bash
(cd 0917-reverse-only-letters/v1-stack-of-letters && make test)
(cd 0917-reverse-only-letters/v2-swap-from-both-ends && make test)
```

**918. Maximum Sum Circular Subarray**

```bash
(cd 0918-maximum-sum-circular-subarray/v1-all-starts-and-lengths && make test)
(cd 0918-maximum-sum-circular-subarray/v2-max-and-min-kadane && make test)
```

**920. Number of Music Playlists**

```bash
(cd 0920-number-of-music-playlists/v1-inclusion-and-exclusion && make test)
(cd 0920-number-of-music-playlists/v2-dp-over-length-and-different-songs && make test)
```

**921. Minimum Add to Make Parentheses Valid**

```bash
(cd 0921-minimum-add-to-make-parentheses-valid/v1-stack-of-unmatched-brackets && make test)
(cd 0921-minimum-add-to-make-parentheses-valid/v2-balance-counter && make test)
```

**923. 3Sum With Multiplicity**

```bash
(cd 0923-3sum-with-multiplicity/v1-count-pair-sums-on-the-way && make test)
(cd 0923-3sum-with-multiplicity/v2-combine-values-not-indices && make test)
```

**924. Minimize Malware Spread**

```bash
(cd 0924-minimize-malware-spread/v1-simulate-every-removal && make test)
(cd 0924-minimize-malware-spread/v2-component-sizes-and-infected-counts && make test)
```

**925. Long Pressed Name**

```bash
(cd 0925-long-pressed-name/v1-compare-groups && make test)
(cd 0925-long-pressed-name/v2-match-or-repeat && make test)
```

**929. Unique Email Addresses**

```bash
(cd 0929-unique-email-addresses/v1-compare-with-all-earlier-ones && make test)
(cd 0929-unique-email-addresses/v2-normal-form-in-a-set && make test)
```

**930. Binary Subarrays With Sum**

```bash
(cd 0930-binary-subarrays-with-sum/v1-all-subarrays && make test)
(cd 0930-binary-subarrays-with-sum/v2-prefix-sums && make test)
(cd 0930-binary-subarrays-with-sum/v3-at-most-goal-minus-at-most-goal-1 && make test)
```

**931. Minimum Falling Path Sum**

```bash
(cd 0931-minimum-falling-path-sum/v1-recursion && make test)
(cd 0931-minimum-falling-path-sum/v2-row-by-row-dp && make test)
```

**933. Number of Recent Calls**

```bash
(cd 0933-number-of-recent-calls/v1-list-and-binary-search && make test)
(cd 0933-number-of-recent-calls/v2-sliding-queue && make test)
```

**934. Shortest Bridge**

```bash
(cd 0934-shortest-bridge/v1-compare-all-pairs-of-land-cells && make test)
(cd 0934-shortest-bridge/v2-dfs-one-island-bfs-outward && make test)
```

**935. Knight Dialer**

```bash
(cd 0935-knight-dialer/v1-memoized-recursion && make test)
(cd 0935-knight-dialer/v2-count-per-digit-step-by-step && make test)
```

**939. Minimum Area Rectangle**

```bash
(cd 0939-minimum-area-rectangle/v1-column-by-column && make test)
(cd 0939-minimum-area-rectangle/v2-two-points-as-a-diagonal && make test)
```

**940. Distinct Subsequences II**

```bash
(cd 0940-distinct-subsequences-ii/v1-collect-them-in-a-set && make test)
(cd 0940-distinct-subsequences-ii/v2-count-by-last-letter && make test)
```

**941. Valid Mountain Array**

```bash
(cd 0941-valid-mountain-array/v1-walk-up-then-down && make test)
(cd 0941-valid-mountain-array/v2-climb-from-both-sides && make test)
```

**945. Minimum Increment to Make Array Unique**

```bash
(cd 0945-minimum-increment-to-make-array-unique/v1-sort-and-raise && make test)
(cd 0945-minimum-increment-to-make-array-unique/v2-push-the-surplus-upwards && make test)
```

**946. Validate Stack Sequences**

```bash
(cd 0946-validate-stack-sequences/v1-simulate-with-a-stack && make test)
(cd 0946-validate-stack-sequences/v2-use-the-input-as-the-stack && make test)
```

**947. Most Stones Removed with Same Row or Column**

```bash
(cd 0947-most-stones-removed-with-same-row-or-column/v1-dfs-over-stones && make test)
(cd 0947-most-stones-removed-with-same-row-or-column/v2-union-rows-and-columns && make test)
```

**950. Reveal Cards In Increasing Order**

```bash
(cd 0950-reveal-cards-in-increasing-order/v1-simulate-on-indices && make test)
(cd 0950-reveal-cards-in-increasing-order/v2-run-the-process-backwards && make test)
```

**953. Verifying an Alien Dictionary**

```bash
(cd 0953-verifying-an-alien-dictionary/v1-translate-and-compare && make test)
(cd 0953-verifying-an-alien-dictionary/v2-compare-neighbours-by-rank && make test)
```

**956. Tallest Billboard**

```bash
(cd 0956-tallest-billboard/v1-three-choices-per-rod && make test)
(cd 0956-tallest-billboard/v2-best-height-for-each-difference && make test)
```

**958. Check Completeness of a Binary Tree**

```bash
(cd 0958-check-completeness-of-a-binary-tree/v1-number-the-places && make test)
(cd 0958-check-completeness-of-a-binary-tree/v2-no-node-after-a-gap && make test)
```

**961. N-Repeated Element in Size 2N Array**

```bash
(cd 0961-n-repeated-element-in-size-2n-array/v1-hash-set && make test)
(cd 0961-n-repeated-element-in-size-2n-array/v2-two-equal-elements-within-four-places && make test)
```

**962. Maximum Width Ramp**

```bash
(cd 0962-maximum-width-ramp/v1-check-all-pairs && make test)
(cd 0962-maximum-width-ramp/v2-sort-the-indices-by-value && make test)
(cd 0962-maximum-width-ramp/v3-stack-of-possible-starts && make test)
```

**965. Univalued Binary Tree**

```bash
(cd 0965-univalued-binary-tree/v1-level-by-level && make test)
(cd 0965-univalued-binary-tree/v2-compare-with-the-parent && make test)
```

**966. Vowel Spellchecker**

```bash
(cd 0966-vowel-spellchecker/v1-compare-with-every-word && make test)
(cd 0966-vowel-spellchecker/v2-three-lookups && make test)
```

**967. Numbers With Same Consecutive Differences**

```bash
(cd 0967-numbers-with-same-consecutive-differences/v1-level-by-level && make test)
(cd 0967-numbers-with-same-consecutive-differences/v2-append-digit-by-digit && make test)
```

**968. Binary Tree Cameras**

```bash
(cd 0968-binary-tree-cameras/v1-tree-dp-with-three-costs && make test)
(cd 0968-binary-tree-cameras/v2-greedy-from-the-leaves && make test)
```

**973. K Closest Points to Origin**

```bash
(cd 0973-k-closest-points-to-origin/v1-sort-all-points && make test)
(cd 0973-k-closest-points-to-origin/v2-max-heap-of-size-k && make test)
(cd 0973-k-closest-points-to-origin/v3-quickselect && make test)
```

**974. Subarray Sums Divisible by K**

```bash
(cd 0974-subarray-sums-divisible-by-k/v1-all-subarrays && make test)
(cd 0974-subarray-sums-divisible-by-k/v2-prefix-remainders && make test)
```

**977. Squares of a Sorted Array**

```bash
(cd 0977-squares-of-a-sorted-array/v1-square-and-sort && make test)
(cd 0977-squares-of-a-sorted-array/v2-two-pointers-from-both-ends && make test)
```

**979. Distribute Coins in Binary Tree**

```bash
(cd 0979-distribute-coins-in-binary-tree/v1-compute-each-subtree-again && make test)
(cd 0979-distribute-coins-in-binary-tree/v2-post-order-surplus && make test)
```

**980. Unique Paths III**

```bash
(cd 0980-unique-paths-iii/v1-memoize-visited-sets && make test)
(cd 0980-unique-paths-iii/v2-walk-and-count-the-free-cells && make test)
```

**981. Time Based Key-Value Store**

```bash
(cd 0981-time-based-key-value-store/v1-scan-the-entries-of-a-key && make test)
(cd 0981-time-based-key-value-store/v2-hash-map-of-sorted-lists && make test)
```

**983. Minimum Cost For Tickets**

```bash
(cd 0983-minimum-cost-for-tickets/v1-recursion-over-the-next-pass && make test)
(cd 0983-minimum-cost-for-tickets/v2-dp-over-travel-days && make test)
```

**986. Interval List Intersections**

```bash
(cd 0986-interval-list-intersections/v1-compare-all-pairs && make test)
(cd 0986-interval-list-intersections/v2-two-pointers && make test)
```

**987. Vertical Order Traversal of a Binary Tree**

```bash
(cd 0987-vertical-order-traversal-of-a-binary-tree/v1-one-heap-per-column && make test)
(cd 0987-vertical-order-traversal-of-a-binary-tree/v2-dfs-coordinates-then-sort && make test)
```

**989. Add to Array-Form of Integer**

```bash
(cd 0989-add-to-array-form-of-integer/v1-blocks-of-nine-digits && make test)
(cd 0989-add-to-array-form-of-integer/v2-the-number-is-the-carry && make test)
```

**990. Satisfiability of Equality Equations**

```bash
(cd 0990-satisfiability-of-equality-equations/v1-color-the-groups && make test)
(cd 0990-satisfiability-of-equality-equations/v2-join-equals-then-check && make test)
```

**991. Broken Calculator**

```bash
(cd 0991-broken-calculator/v1-breadth-first-search && make test)
(cd 0991-broken-calculator/v2-work-backwards-from-the-target && make test)
```

**992. Subarrays with K Different Integers**

```bash
(cd 0992-subarrays-with-k-different-integers/v1-extend-every-start && make test)
(cd 0992-subarrays-with-k-different-integers/v2-at-most-k-minus-at-most-k-1 && make test)
```

**993. Cousins in Binary Tree**

```bash
(cd 0993-cousins-in-binary-tree/v1-depth-and-parent-of-both && make test)
(cd 0993-cousins-in-binary-tree/v2-level-by-level && make test)
```

**994. Rotting Oranges**

```bash
(cd 0994-rotting-oranges/v1-scan-the-grid-every-minute && make test)
(cd 0994-rotting-oranges/v2-multi-source-bfs && make test)
```

**997. Find the Town Judge**

```bash
(cd 0997-find-the-town-judge/v1-matrix-of-trust && make test)
(cd 0997-find-the-town-judge/v2-trust-score && make test)
```

**1000. Minimum Cost to Merge Stones**

```bash
(cd 1000-minimum-cost-to-merge-stones/v1-number-of-piles-as-a-state && make test)
(cd 1000-minimum-cost-to-merge-stones/v2-merge-as-far-as-possible && make test)
```

**1002. Find Common Characters**

```bash
(cd 1002-find-common-characters/v1-cross-out-letters && make test)
(cd 1002-find-common-characters/v2-minimum-of-the-letter-counts && make test)
```

**1004. Max Consecutive Ones III**

```bash
(cd 1004-max-consecutive-ones-iii/v1-extend-from-each-start && make test)
(cd 1004-max-consecutive-ones-iii/v2-sliding-window-with-a-zero-budget && make test)
```

**1005. Maximize Sum Of Array After K Negations**

```bash
(cd 1005-maximize-sum-of-array-after-k-negations/v1-sort-and-flip && make test)
(cd 1005-maximize-sum-of-array-after-k-negations/v2-counting-sort-by-value && make test)
```

**1008. Construct Binary Search Tree from Preorder Traversal**

```bash
(cd 1008-construct-binary-search-tree-from-preorder-traversal/v1-insert-one-by-one && make test)
(cd 1008-construct-binary-search-tree-from-preorder-traversal/v2-stack-of-open-ancestors && make test)
(cd 1008-construct-binary-search-tree-from-preorder-traversal/v3-recursion-with-an-upper-bound && make test)
```

**1009. Complement of Base 10 Integer**

```bash
(cd 1009-complement-of-base-10-integer/v1-turn-each-bit-around && make test)
(cd 1009-complement-of-base-10-integer/v2-all-ones-mask && make test)
```

**1010. Pairs of Songs With Total Durations Divisible by 60**

```bash
(cd 1010-pairs-of-songs-with-total-durations-divisible-by-60/v1-check-all-pairs && make test)
(cd 1010-pairs-of-songs-with-total-durations-divisible-by-60/v2-count-remainders && make test)
```

**1011. Capacity To Ship Packages Within D Days**

```bash
(cd 1011-capacity-to-ship-packages-within-d-days/v1-try-every-capacity && make test)
(cd 1011-capacity-to-ship-packages-within-d-days/v2-binary-search-on-the-capacity && make test)
```

**1014. Best Sightseeing Pair**

```bash
(cd 1014-best-sightseeing-pair/v1-score-all-pairs && make test)
(cd 1014-best-sightseeing-pair/v2-keep-the-best-left-spot && make test)
```

**1015. Smallest Integer Divisible by K**

```bash
(cd 1015-smallest-integer-divisible-by-k/v1-remember-all-remainders && make test)
(cd 1015-smallest-integer-divisible-by-k/v2-follow-the-remainder && make test)
```

**1019. Next Greater Node In Linked List**

```bash
(cd 1019-next-greater-node-in-linked-list/v1-search-ahead-from-each-node && make test)
(cd 1019-next-greater-node-in-linked-list/v2-waiting-nodes-on-a-stack && make test)
```

**1020. Number of Enclaves**

```bash
(cd 1020-number-of-enclaves/v1-flood-fill-from-the-border && make test)
(cd 1020-number-of-enclaves/v2-union-find-with-an-outside-node && make test)
```

**1021. Remove Outermost Parentheses**

```bash
(cd 1021-remove-outermost-parentheses/v1-cut-out-primitive-parts && make test)
(cd 1021-remove-outermost-parentheses/v2-depth-counter && make test)
```

**1025. Divisor Game**

```bash
(cd 1025-divisor-game/v1-table-of-winning-numbers && make test)
(cd 1025-divisor-game/v2-even-numbers-win && make test)
```

**1027. Longest Arithmetic Subsequence**

```bash
(cd 1027-longest-arithmetic-subsequence/v1-fix-the-first-two-elements && make test)
(cd 1027-longest-arithmetic-subsequence/v2-dp-by-last-index-and-difference && make test)
```

**1028. Recover a Tree From Preorder Traversal**

```bash
(cd 1028-recover-a-tree-from-preorder-traversal/v1-recursion-with-a-position && make test)
(cd 1028-recover-a-tree-from-preorder-traversal/v2-stack-of-the-current-path && make test)
```

**1029. Two City Scheduling**

```bash
(cd 1029-two-city-scheduling/v1-table-by-people-in-the-first-city && make test)
(cd 1029-two-city-scheduling/v2-sort-by-cost-difference && make test)
```

**1039. Minimum Score Triangulation of Polygon**

```bash
(cd 1039-minimum-score-triangulation-of-polygon/v1-plain-recursion && make test)
(cd 1039-minimum-score-triangulation-of-polygon/v2-the-triangle-on-each-edge && make test)
```

**1041. Robot Bounded In Circle**

```bash
(cd 1041-robot-bounded-in-circle/v1-walk-four-rounds && make test)
(cd 1041-robot-bounded-in-circle/v2-one-round-is-enough && make test)
```

**1043. Partition Array for Maximum Sum**

```bash
(cd 1043-partition-array-for-maximum-sum/v1-try-every-division && make test)
(cd 1043-partition-array-for-maximum-sum/v2-dp-over-the-last-part && make test)
```

**1044. Longest Duplicate Substring**

```bash
(cd 1044-longest-duplicate-substring/v1-compare-all-pairs-of-starts && make test)
(cd 1044-longest-duplicate-substring/v2-binary-search-with-a-rolling-hash && make test)
```

**1046. Last Stone Weight**

```bash
(cd 1046-last-stone-weight/v1-sort-again-each-time && make test)
(cd 1046-last-stone-weight/v2-max-heap-simulation && make test)
```

**1047. Remove All Adjacent Duplicates In String**

```bash
(cd 1047-remove-all-adjacent-duplicates-in-string/v1-delete-pairs-repeatedly && make test)
(cd 1047-remove-all-adjacent-duplicates-in-string/v2-stack-via-string-buffer && make test)
```

**1048. Longest String Chain**

```bash
(cd 1048-longest-string-chain/v1-compare-every-pair-of-words && make test)
(cd 1048-longest-string-chain/v2-dp-with-a-hash-map-of-words && make test)
```

**1049. Last Stone Weight II**

```bash
(cd 1049-last-stone-weight-ii/v1-try-all-signs && make test)
(cd 1049-last-stone-weight-ii/v2-subset-sums-up-to-half && make test)
```

**1051. Height Checker**

```bash
(cd 1051-height-checker/v1-sort-a-copy && make test)
(cd 1051-height-checker/v2-counting-sort && make test)
```

**1052. Grumpy Bookstore Owner**

```bash
(cd 1052-grumpy-bookstore-owner/v1-try-every-window && make test)
(cd 1052-grumpy-bookstore-owner/v2-slide-over-the-lost-customers && make test)
```

**1071. Greatest Common Divisor of Strings**

```bash
(cd 1071-greatest-common-divisor-of-strings/v1-try-all-beginnings && make test)
(cd 1071-greatest-common-divisor-of-strings/v2-concatenation-check-gcd && make test)
```

**1081. Smallest Subsequence of Distinct Characters**

```bash
(cd 1081-smallest-subsequence-of-distinct-characters/v1-try-all-subsequences && make test)
(cd 1081-smallest-subsequence-of-distinct-characters/v2-greedy-stack && make test)
```

**1091. Shortest Path in Binary Matrix**

```bash
(cd 1091-shortest-path-in-binary-matrix/v1-8-direction-bfs && make test)
(cd 1091-shortest-path-in-binary-matrix/v2-prefer-cells-near-the-goal && make test)
```

**1092. Shortest Common Supersequence**

```bash
(cd 1092-shortest-common-supersequence/v1-store-the-strings-themselves && make test)
(cd 1092-shortest-common-supersequence/v2-common-letters-once && make test)
```

**1094. Car Pooling**

```bash
(cd 1094-car-pooling/v1-count-at-each-boarding && make test)
(cd 1094-car-pooling/v2-heap-of-running-trips && make test)
(cd 1094-car-pooling/v3-difference-array-sweep && make test)
```

**1095. Find in Mountain Array**

```bash
(cd 1095-find-in-mountain-array/v1-read-from-the-left && make test)
(cd 1095-find-in-mountain-array/v2-three-binary-searches && make test)
```

**1108. Defanging an IP Address**

```bash
(cd 1108-defanging-an-ip-address/v1-read-and-print-with-the-library && make test)
(cd 1108-defanging-an-ip-address/v2-copy-with-replacement && make test)
```

**1109. Corporate Flight Bookings**

```bash
(cd 1109-corporate-flight-bookings/v1-add-to-every-flight && make test)
(cd 1109-corporate-flight-bookings/v2-record-only-the-changes && make test)
```

**1110. Delete Nodes And Return Forest**

```bash
(cd 1110-delete-nodes-and-return-forest/v1-post-order-with-a-delete-set && make test)
(cd 1110-delete-nodes-and-return-forest/v2-level-by-level && make test)
```

**1122. Relative Sort Array**

```bash
(cd 1122-relative-sort-array/v1-sort-with-a-rank-map && make test)
(cd 1122-relative-sort-array/v2-counting-sort && make test)
```

**1137. N-th Tribonacci Number**

```bash
(cd 1137-n-th-tribonacci-number/v1-memoized-recursion && make test)
(cd 1137-n-th-tribonacci-number/v2-three-rolling-values && make test)
```

**1143. Longest Common Subsequence**

```bash
(cd 1143-longest-common-subsequence/v1-recursion && make test)
(cd 1143-longest-common-subsequence/v2-2d-dp-table && make test)
```

**1146. Snapshot Array**

```bash
(cd 1146-snapshot-array/v1-copy-the-array-on-every-snap && make test)
(cd 1146-snapshot-array/v2-history-per-index-with-binary-search && make test)
```

**1155. Number of Dice Rolls With Target Sum**

```bash
(cd 1155-number-of-dice-rolls-with-target-sum/v1-recursion-with-memory && make test)
(cd 1155-number-of-dice-rolls-with-target-sum/v2-dp-over-dice-and-sums && make test)
```

**1160. Find Words That Can Be Formed by Characters**

```bash
(cd 1160-find-words-that-can-be-formed-by-characters/v1-cross-out-letters && make test)
(cd 1160-find-words-that-can-be-formed-by-characters/v2-compare-letter-counts && make test)
```

**1161. Maximum Level Sum of a Binary Tree**

```bash
(cd 1161-maximum-level-sum-of-a-binary-tree/v1-level-order-bfs && make test)
(cd 1161-maximum-level-sum-of-a-binary-tree/v2-depth-first-search && make test)
```

**1162. As Far from Land as Possible**

```bash
(cd 1162-as-far-from-land-as-possible/v1-compare-with-all-land-cells && make test)
(cd 1162-as-far-from-land-as-possible/v2-multi-source-bfs && make test)
(cd 1162-as-far-from-land-as-possible/v3-two-passes-over-the-grid && make test)
```

**1163. Last Substring in Lexicographical Order**

```bash
(cd 1163-last-substring-in-lexicographical-order/v1-compare-all-suffixes && make test)
(cd 1163-last-substring-in-lexicographical-order/v2-compare-two-candidates && make test)
```

**1169. Invalid Transactions**

```bash
(cd 1169-invalid-transactions/v1-compare-all-pairs && make test)
(cd 1169-invalid-transactions/v2-window-of-60-minutes-per-name && make test)
```

**1171. Remove Zero Sum Consecutive Nodes from Linked List**

```bash
(cd 1171-remove-zero-sum-consecutive-nodes-from-linked-list/v1-search-from-each-node && make test)
(cd 1171-remove-zero-sum-consecutive-nodes-from-linked-list/v2-last-node-for-each-prefix-sum && make test)
```

**1186. Maximum Subarray Sum with One Deletion**

```bash
(cd 1186-maximum-subarray-sum-with-one-deletion/v1-best-sums-on-both-sides && make test)
(cd 1186-maximum-subarray-sum-with-one-deletion/v2-two-running-sums && make test)
```

**1189. Maximum Number of Balloons**

```bash
(cd 1189-maximum-number-of-balloons/v1-take-out-one-word-after-the-other && make test)
(cd 1189-maximum-number-of-balloons/v2-letter-counts && make test)
```

**1190. Reverse Substrings Between Each Pair of Parentheses**

```bash
(cd 1190-reverse-substrings-between-each-pair-of-parentheses/v1-reverse-with-a-stack-of-positions && make test)
(cd 1190-reverse-substrings-between-each-pair-of-parentheses/v2-walk-through-the-brackets && make test)
```

**1192. Critical Connections in a Network**

```bash
(cd 1192-critical-connections-in-a-network/v1-remove-each-connection && make test)
(cd 1192-critical-connections-in-a-network/v2-tarjan-s-bridges && make test)
```

**1200. Minimum Absolute Difference**

```bash
(cd 1200-minimum-absolute-difference/v1-compare-every-pair && make test)
(cd 1200-minimum-absolute-difference/v2-sort-and-compare-neighbours && make test)
```

**1202. Smallest String With Swaps**

```bash
(cd 1202-smallest-string-with-swaps/v1-dfs-groups-and-sorting && make test)
(cd 1202-smallest-string-with-swaps/v2-union-positions-sort-each-group && make test)
```

**1206. Design Skiplist**

```bash
(cd 1206-design-skiplist/v1-sorted-linked-list && make test)
(cd 1206-design-skiplist/v2-skip-list && make test)
```

**1207. Unique Number of Occurrences**

```bash
(cd 1207-unique-number-of-occurrences/v1-sort-twice && make test)
(cd 1207-unique-number-of-occurrences/v2-counts-set-of-counts && make test)
```

**1209. Remove All Adjacent Duplicates in String II**

```bash
(cd 1209-remove-all-adjacent-duplicates-in-string-ii/v1-search-the-next-group-again-and-again && make test)
(cd 1209-remove-all-adjacent-duplicates-in-string-ii/v2-stack-of-runs && make test)
```

**1217. Minimum Cost to Move Chips to The Same Position**

```bash
(cd 1217-minimum-cost-to-move-chips-to-the-same-position/v1-try-each-position-as-target && make test)
(cd 1217-minimum-cost-to-move-chips-to-the-same-position/v2-count-odd-and-even && make test)
```

**1219. Path with Maximum Gold**

```bash
(cd 1219-path-with-maximum-gold/v1-backtracking-from-every-cell && make test)
(cd 1219-path-with-maximum-gold/v2-remember-sets-of-visited-cells && make test)
```

**1221. Split a String in Balanced Strings**

```bash
(cd 1221-split-a-string-in-balanced-strings/v1-stack-of-open-letters && make test)
(cd 1221-split-a-string-in-balanced-strings/v2-cut-at-every-zero && make test)
```

**1233. Remove Sub-Folders from the Filesystem**

```bash
(cd 1233-remove-sub-folders-from-the-filesystem/v1-look-up-all-parents && make test)
(cd 1233-remove-sub-folders-from-the-filesystem/v2-sort-and-compare-with-the-last-kept && make test)
(cd 1233-remove-sub-folders-from-the-filesystem/v3-trie-of-folder-names && make test)
```

**1235. Maximum Profit in Job Scheduling**

```bash
(cd 1235-maximum-profit-in-job-scheduling/v1-dp-scanning-earlier-jobs && make test)
(cd 1235-maximum-profit-in-job-scheduling/v2-dp-with-binary-search && make test)
```

**1248. Count Number of Nice Subarrays**

```bash
(cd 1248-count-number-of-nice-subarrays/v1-extend-every-start && make test)
(cd 1248-count-number-of-nice-subarrays/v2-prefix-counts-of-odd-numbers && make test)
(cd 1248-count-number-of-nice-subarrays/v3-window-with-a-count-of-starts && make test)
```

**1249. Minimum Remove to Make Valid Parentheses**

```bash
(cd 1249-minimum-remove-to-make-valid-parentheses/v1-stack-of-open-indices && make test)
(cd 1249-minimum-remove-to-make-valid-parentheses/v2-two-passes-with-counters && make test)
```

**1250. Check If It Is a Good Array**

```bash
(cd 1250-check-if-it-is-a-good-array/v1-search-a-common-divisor && make test)
(cd 1250-check-if-it-is-a-good-array/v2-greatest-common-divisor && make test)
```

**1254. Number of Closed Islands**

```bash
(cd 1254-number-of-closed-islands/v1-sink-border-islands-then-count && make test)
(cd 1254-number-of-closed-islands/v2-ask-each-island-once && make test)
```

**1260. Shift 2D Grid**

```bash
(cd 1260-shift-2d-grid/v1-shift-step-by-step && make test)
(cd 1260-shift-2d-grid/v2-flat-index-rotation && make test)
```

**1262. Greatest Sum Divisible by Three**

```bash
(cd 1262-greatest-sum-divisible-by-three/v1-remove-as-little-as-possible && make test)
(cd 1262-greatest-sum-divisible-by-three/v2-best-sum-per-remainder && make test)
```

**1266. Minimum Time Visiting All Points**

```bash
(cd 1266-minimum-time-visiting-all-points/v1-walk-step-by-step && make test)
(cd 1266-minimum-time-visiting-all-points/v2-larger-of-the-two-distances && make test)
```

**1268. Search Suggestions System**

```bash
(cd 1268-search-suggestions-system/v1-test-all-products && make test)
(cd 1268-search-suggestions-system/v2-sort-binary-search-per-prefix && make test)
```

**1275. Find Winner on a Tic Tac Toe Game**

```bash
(cd 1275-find-winner-on-a-tic-tac-toe-game/v1-play-and-check-all-lines && make test)
(cd 1275-find-winner-on-a-tic-tac-toe-game/v2-count-marks-per-line && make test)
```

**1277. Count Square Submatrices with All Ones**

```bash
(cd 1277-count-square-submatrices-with-all-ones/v1-grow-a-square-from-each-corner && make test)
(cd 1277-count-square-submatrices-with-all-ones/v2-dp-on-the-bottom-right-corner && make test)
```

**1281. Subtract the Product and Sum of Digits of an Integer**

```bash
(cd 1281-subtract-the-product-and-sum-of-digits-of-an-integer/v1-work-on-the-text && make test)
(cd 1281-subtract-the-product-and-sum-of-digits-of-an-integer/v2-take-off-digits && make test)
```

**1283. Find the Smallest Divisor Given a Threshold**

```bash
(cd 1283-find-the-smallest-divisor-given-a-threshold/v1-try-one-divisor-after-another && make test)
(cd 1283-find-the-smallest-divisor-given-a-threshold/v2-binary-search-on-the-divisor && make test)
```

**1288. Remove Covered Intervals**

```bash
(cd 1288-remove-covered-intervals/v1-compare-all-pairs && make test)
(cd 1288-remove-covered-intervals/v2-sort-then-one-pass && make test)
```

**1290. Convert Binary Number in a Linked List to Integer**

```bash
(cd 1290-convert-binary-number-in-a-linked-list-to-integer/v1-build-a-string-and-parse-it && make test)
(cd 1290-convert-binary-number-in-a-linked-list-to-integer/v2-shift-and-add && make test)
```

**1291. Sequential Digits**

```bash
(cd 1291-sequential-digits/v1-enumerate-by-length-and-start && make test)
(cd 1291-sequential-digits/v2-queue-of-growing-numbers && make test)
```

**1293. Shortest Path in a Grid with Obstacles Elimination**

```bash
(cd 1293-shortest-path-in-a-grid-with-obstacles-elimination/v1-bfs-over-all-states && make test)
(cd 1293-shortest-path-in-a-grid-with-obstacles-elimination/v2-bfs-that-remembers-spare-removals && make test)
```

**1295. Find Numbers with Even Number of Digits**

```bash
(cd 1295-find-numbers-with-even-number-of-digits/v1-length-of-the-text && make test)
(cd 1295-find-numbers-with-even-number-of-digits/v2-digit-counting && make test)
```

**1297. Maximum Number of Occurrences of a Substring**

```bash
(cd 1297-maximum-number-of-occurrences-of-a-substring/v1-count-every-allowed-length && make test)
(cd 1297-maximum-number-of-occurrences-of-a-substring/v2-only-the-smallest-size-matters && make test)
```

**1299. Replace Elements with Greatest Element on Right Side**

```bash
(cd 1299-replace-elements-with-greatest-element-on-right-side/v1-search-the-maximum-each-time && make test)
(cd 1299-replace-elements-with-greatest-element-on-right-side/v2-right-to-left-running-maximum && make test)
```

**1304. Find N Unique Integers Sum up to Zero**

```bash
(cd 1304-find-n-unique-integers-sum-up-to-zero/v1-symmetric-pairs && make test)
(cd 1304-find-n-unique-integers-sum-up-to-zero/v2-balance-with-the-last-number && make test)
```

**1305. All Elements in Two Binary Search Trees**

```bash
(cd 1305-all-elements-in-two-binary-search-trees/v1-collect-and-sort && make test)
(cd 1305-all-elements-in-two-binary-search-trees/v2-in-order-lists-then-merge && make test)
```

**1306. Jump Game III**

```bash
(cd 1306-jump-game-iii/v1-recursion-with-marks-in-the-array && make test)
(cd 1306-jump-game-iii/v2-breadth-first-search && make test)
```

**1312. Minimum Insertion Steps to Make a String Palindrome**

```bash
(cd 1312-minimum-insertion-steps-to-make-a-string-palindrome/v1-longest-common-subsequence-with-the-reverse && make test)
(cd 1312-minimum-insertion-steps-to-make-a-string-palindrome/v2-interval-dp-in-one-row && make test)
```

**1318. Minimum Flips to Make a OR b Equal to c**

```bash
(cd 1318-minimum-flips-to-make-a-or-b-equal-to-c/v1-per-bit-counting && make test)
(cd 1318-minimum-flips-to-make-a-or-b-equal-to-c/v2-handle-all-bits-at-once && make test)
```

**1319. Number of Operations to Make Network Connected**

```bash
(cd 1319-number-of-operations-to-make-network-connected/v1-count-components-with-dfs && make test)
(cd 1319-number-of-operations-to-make-network-connected/v2-count-components && make test)
```

**1323. Maximum 69 Number**

```bash
(cd 1323-maximum-69-number/v1-replace-in-the-string && make test)
(cd 1323-maximum-69-number/v2-raise-the-first-6 && make test)
```

**1325. Delete Leaves With a Given Value**

```bash
(cd 1325-delete-leaves-with-a-given-value/v1-repeat-until-nothing-changes && make test)
(cd 1325-delete-leaves-with-a-given-value/v2-post-order-pruning && make test)
```

**1326. Minimum Number of Taps to Open to Water a Garden**

```bash
(cd 1326-minimum-number-of-taps-to-open-to-water-a-garden/v1-dp-over-the-covered-length && make test)
(cd 1326-minimum-number-of-taps-to-open-to-water-a-garden/v2-greedy-reach && make test)
```

**1328. Break a Palindrome**

```bash
(cd 1328-break-a-palindrome/v1-try-every-replacement && make test)
(cd 1328-break-a-palindrome/v2-first-letter-that-is-not-a && make test)
```

**1329. Sort the Matrix Diagonally**

```bash
(cd 1329-sort-the-matrix-diagonally/v1-collect-all-diagonals && make test)
(cd 1329-sort-the-matrix-diagonally/v2-counting-sort-per-diagonal && make test)
```

**1331. Rank Transform of an Array**

```bash
(cd 1331-rank-transform-of-an-array/v1-count-smaller-values && make test)
(cd 1331-rank-transform-of-an-array/v2-sort-and-number-the-values && make test)
```

**1334. Find the City With the Smallest Number of Neighbors at a Threshold Distance**

```bash
(cd 1334-find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/v1-dijkstra-from-each-city && make test)
(cd 1334-find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/v2-floyd-warshall && make test)
```

**1335. Minimum Difficulty of a Job Schedule**

```bash
(cd 1335-minimum-difficulty-of-a-job-schedule/v1-memoless-recursion && make test)
(cd 1335-minimum-difficulty-of-a-job-schedule/v2-dp-over-the-last-day && make test)
(cd 1335-minimum-difficulty-of-a-job-schedule/v3-dp-with-a-monotonic-stack && make test)
```

**1337. The K Weakest Rows in a Matrix**

```bash
(cd 1337-the-k-weakest-rows-in-a-matrix/v1-binary-search-counts-sort && make test)
(cd 1337-the-k-weakest-rows-in-a-matrix/v2-column-by-column && make test)
```

**1339. Maximum Product of Splitted Binary Tree**

```bash
(cd 1339-maximum-product-of-splitted-binary-tree/v1-sum-every-part-again && make test)
(cd 1339-maximum-product-of-splitted-binary-tree/v2-all-subtree-sums && make test)
```

**1342. Number of Steps to Reduce a Number to Zero**

```bash
(cd 1342-number-of-steps-to-reduce-a-number-to-zero/v1-simulation && make test)
(cd 1342-number-of-steps-to-reduce-a-number-to-zero/v2-read-the-bits && make test)
```

**1343. Number of Sub-arrays of Size K and Average Greater than or Equal to Threshold**

```bash
(cd 1343-number-of-sub-arrays-of-size-k-and-average-greater-than-or-equal-to-threshold/v1-add-up-each-window && make test)
(cd 1343-number-of-sub-arrays-of-size-k-and-average-greater-than-or-equal-to-threshold/v2-prefix-sums && make test)
(cd 1343-number-of-sub-arrays-of-size-k-and-average-greater-than-or-equal-to-threshold/v3-compare-sums-not-averages && make test)
```

**1344. Angle Between Hands of a Clock**

```bash
(cd 1344-angle-between-hands-of-a-clock/v1-move-the-clock-minute-by-minute && make test)
(cd 1344-angle-between-hands-of-a-clock/v2-position-of-each-hand && make test)
```

**1345. Jump Game IV**

```bash
(cd 1345-jump-game-iv/v1-scan-for-equal-values-each-time && make test)
(cd 1345-jump-game-iv/v2-bfs-that-uses-each-value-once && make test)
```

**1347. Minimum Number of Steps to Make Two Strings Anagram**

```bash
(cd 1347-minimum-number-of-steps-to-make-two-strings-anagram/v1-cross-out-matching-letters && make test)
(cd 1347-minimum-number-of-steps-to-make-two-strings-anagram/v2-count-the-surplus && make test)
```

**1351. Count Negative Numbers in a Sorted Matrix**

```bash
(cd 1351-count-negative-numbers-in-a-sorted-matrix/v1-binary-search-in-each-row && make test)
(cd 1351-count-negative-numbers-in-a-sorted-matrix/v2-staircase-walk && make test)
```

**1352. Product of the Last K Numbers**

```bash
(cd 1352-product-of-the-last-k-numbers/v1-multiply-on-demand && make test)
(cd 1352-product-of-the-last-k-numbers/v2-prefix-products-that-restart-at-0 && make test)
```

**1353. Maximum Number of Events That Can Be Attended**

```bash
(cd 1353-maximum-number-of-events-that-can-be-attended/v1-next-free-day-with-union-find && make test)
(cd 1353-maximum-number-of-events-that-can-be-attended/v2-day-by-day-with-a-min-heap && make test)
```

**1356. Sort Integers by The Number of 1 Bits**

```bash
(cd 1356-sort-integers-by-the-number-of-1-bits/v1-insertion-sort-with-two-criteria && make test)
(cd 1356-sort-integers-by-the-number-of-1-bits/v2-one-number-as-the-key && make test)
```

**1358. Number of Substrings Containing All Three Characters**

```bash
(cd 1358-number-of-substrings-containing-all-three-characters/v1-extend-from-every-start && make test)
(cd 1358-number-of-substrings-containing-all-three-characters/v2-last-position-of-each-letter && make test)
```

**1365. How Many Numbers Are Smaller Than the Current Number**

```bash
(cd 1365-how-many-numbers-are-smaller-than-the-current-number/v1-compare-all-pairs && make test)
(cd 1365-how-many-numbers-are-smaller-than-the-current-number/v2-position-in-sorted-order && make test)
(cd 1365-how-many-numbers-are-smaller-than-the-current-number/v3-counting-sort-prefix-sums && make test)
```

**1366. Rank Teams by Votes**

```bash
(cd 1366-rank-teams-by-votes/v1-stable-sort-from-the-last-place && make test)
(cd 1366-rank-teams-by-votes/v2-sort-by-vote-counts && make test)
```

**1368. Minimum Cost to Make at Least One Valid Path in a Grid**

```bash
(cd 1368-minimum-cost-to-make-at-least-one-valid-path-in-a-grid/v1-dijkstra-with-a-heap && make test)
(cd 1368-minimum-cost-to-make-at-least-one-valid-path-in-a-grid/v2-0-1-breadth-first-search && make test)
```

**1372. Longest ZigZag Path in a Binary Tree**

```bash
(cd 1372-longest-zigzag-path-in-a-binary-tree/v1-walk-from-every-node && make test)
(cd 1372-longest-zigzag-path-in-a-binary-tree/v2-dfs-with-two-lengths && make test)
```

**1376. Time Needed to Inform All Employees**

```bash
(cd 1376-time-needed-to-inform-all-employees/v1-bfs-down-the-management-tree && make test)
(cd 1376-time-needed-to-inform-all-employees/v2-climb-up-to-the-head && make test)
```

**1380. Lucky Numbers in a Matrix**

```bash
(cd 1380-lucky-numbers-in-a-matrix/v1-test-each-cell && make test)
(cd 1380-lucky-numbers-in-a-matrix/v2-row-minima-and-column-maxima && make test)
```

**1381. Design a Stack With Increment Operation**

```bash
(cd 1381-design-a-stack-with-increment-operation/v1-change-the-values-directly && make test)
(cd 1381-design-a-stack-with-increment-operation/v2-lazy-increments && make test)
```

**1382. Balance a Binary Search Tree**

```bash
(cd 1382-balance-a-binary-search-tree/v1-rotations-only && make test)
(cd 1382-balance-a-binary-search-tree/v2-rebuild-from-the-sorted-order && make test)
```

**1383. Maximum Performance of a Team**

```bash
(cd 1383-maximum-performance-of-a-team/v1-collect-candidates-per-minimum && make test)
(cd 1383-maximum-performance-of-a-team/v2-fix-the-lowest-efficiency && make test)
```

**1385. Find the Distance Value Between Two Arrays**

```bash
(cd 1385-find-the-distance-value-between-two-arrays/v1-compare-all-pairs && make test)
(cd 1385-find-the-distance-value-between-two-arrays/v2-closest-element-by-bisection && make test)
```

**1386. Cinema Seat Allocation**

```bash
(cd 1386-cinema-seat-allocation/v1-sort-the-reservations && make test)
(cd 1386-cinema-seat-allocation/v2-bit-mask-per-row && make test)
```

**1390. Four Divisors**

```bash
(cd 1390-four-divisors/v1-trial-division && make test)
(cd 1390-four-divisors/v2-sieve-of-divisor-sums && make test)
```

**1392. Longest Happy Prefix**

```bash
(cd 1392-longest-happy-prefix/v1-compare-every-length && make test)
(cd 1392-longest-happy-prefix/v2-rolling-hash && make test)
(cd 1392-longest-happy-prefix/v3-prefix-function && make test)
```

**1394. Find Lucky Integer in an Array**

```bash
(cd 1394-find-lucky-integer-in-an-array/v1-sort-and-measure-groups && make test)
(cd 1394-find-lucky-integer-in-an-array/v2-count-then-search-from-the-top && make test)
```

**1396. Design Underground System**

```bash
(cd 1396-design-underground-system/v1-list-of-all-trips && make test)
(cd 1396-design-underground-system/v2-two-hash-maps && make test)
```

**1399. Count Largest Group**

```bash
(cd 1399-count-largest-group/v1-digit-sum-of-every-number && make test)
(cd 1399-count-largest-group/v2-count-by-digits && make test)
```

**1400. Construct K Palindrome Strings**

```bash
(cd 1400-construct-k-palindrome-strings/v1-sort-the-letters && make test)
(cd 1400-construct-k-palindrome-strings/v2-count-odd-letters && make test)
```

**1404. Number of Steps to Reduce a Number in Binary Representation to One**

```bash
(cd 1404-number-of-steps-to-reduce-a-number-in-binary-representation-to-one/v1-simulate-on-the-digits && make test)
(cd 1404-number-of-steps-to-reduce-a-number-in-binary-representation-to-one/v2-count-with-a-carry && make test)
```

**1405. Longest Happy String**

```bash
(cd 1405-longest-happy-string/v1-heap-of-letters && make test)
(cd 1405-longest-happy-string/v2-greedy-by-remaining-count && make test)
```

**1406. Stone Game III**

```bash
(cd 1406-stone-game-iii/v1-plain-recursion && make test)
(cd 1406-stone-game-iii/v2-best-lead-from-the-end && make test)
```

**1408. String Matching in an Array**

```bash
(cd 1408-string-matching-in-an-array/v1-compare-all-pairs && make test)
(cd 1408-string-matching-in-an-array/v2-trie-of-all-suffixes && make test)
```

**1411. Number of Ways to Paint N × 3 Grid**

```bash
(cd 1411-number-of-ways-to-paint-n-3-grid/v1-row-by-row && make test)
(cd 1411-number-of-ways-to-paint-n-3-grid/v2-matrix-power && make test)
```

**1413. Minimum Value to Get Positive Step by Step Sum**

```bash
(cd 1413-minimum-value-to-get-positive-step-by-step-sum/v1-try-start-values && make test)
(cd 1413-minimum-value-to-get-positive-step-by-step-sum/v2-lowest-prefix-sum && make test)
```

**1415. The k-th Lexicographical String of All Happy Strings of Length n**

```bash
(cd 1415-the-k-th-lexicographical-string-of-all-happy-strings-of-length-n/v1-build-them-in-order && make test)
(cd 1415-the-k-th-lexicographical-string-of-all-happy-strings-of-length-n/v2-compute-each-letter && make test)
```

**1423. Maximum Points You Can Obtain from Cards**

```bash
(cd 1423-maximum-points-you-can-obtain-from-cards/v1-recursion-on-both-ends && make test)
(cd 1423-maximum-points-you-can-obtain-from-cards/v2-window-over-the-cards-you-leave && make test)
```

**1424. Diagonal Traverse II**

```bash
(cd 1424-diagonal-traverse-ii/v1-buckets-by-i-j && make test)
(cd 1424-diagonal-traverse-ii/v2-breadth-first-search && make test)
```

**1431. Kids With the Greatest Number of Candies**

```bash
(cd 1431-kids-with-the-greatest-number-of-candies/v1-compare-with-every-other-kid && make test)
(cd 1431-kids-with-the-greatest-number-of-candies/v2-compare-with-the-maximum && make test)
```

**1432. Max Difference You Can Get From Changing an Integer**

```bash
(cd 1432-max-difference-you-can-get-from-changing-an-integer/v1-try-all-replacements && make test)
(cd 1432-max-difference-you-can-get-from-changing-an-integer/v2-choose-the-best-digit-directly && make test)
```

**1436. Destination City**

```bash
(cd 1436-destination-city/v1-follow-the-paths && make test)
(cd 1436-destination-city/v2-set-of-start-cities && make test)
```

**1438. Longest Continuous Subarray With Absolute Diff Less Than or Equal to Limit**

```bash
(cd 1438-longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/v1-extend-from-each-start && make test)
(cd 1438-longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/v2-window-with-a-sorted-map && make test)
(cd 1438-longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/v3-window-with-max-min-deques && make test)
```

**1443. Minimum Time to Collect All Apples in a Tree**

```bash
(cd 1443-minimum-time-to-collect-all-apples-in-a-tree/v1-ask-every-subtree && make test)
(cd 1443-minimum-time-to-collect-all-apples-in-a-tree/v2-climb-up-from-each-apple && make test)
```

**1446. Consecutive Characters**

```bash
(cd 1446-consecutive-characters/v1-extend-from-each-index && make test)
(cd 1446-consecutive-characters/v2-length-of-the-current-run && make test)
```

**1448. Count Good Nodes in Binary Tree**

```bash
(cd 1448-count-good-nodes-in-binary-tree/v1-compare-with-all-ancestors && make test)
(cd 1448-count-good-nodes-in-binary-tree/v2-dfs-with-path-maximum && make test)
(cd 1448-count-good-nodes-in-binary-tree/v3-stack-of-nodes-and-maxima && make test)
```

**1456. Maximum Number of Vowels in a Substring of Given Length**

```bash
(cd 1456-maximum-number-of-vowels-in-a-substring-of-given-length/v1-count-each-part-again && make test)
(cd 1456-maximum-number-of-vowels-in-a-substring-of-given-length/v2-fixed-sliding-window && make test)
```

**1458. Max Dot Product of Two Subsequences**

```bash
(cd 1458-max-dot-product-of-two-subsequences/v1-choose-every-next-pair && make test)
(cd 1458-max-dot-product-of-two-subsequences/v2-pairs-of-prefixes && make test)
```

**1461. Check If a String Contains All Binary Codes of Size K**

```bash
(cd 1461-check-if-a-string-contains-all-binary-codes-of-size-k/v1-set-of-substrings && make test)
(cd 1461-check-if-a-string-contains-all-binary-codes-of-size-k/v2-rolling-number && make test)
```

**1462. Course Schedule IV**

```bash
(cd 1462-course-schedule-iv/v1-search-for-each-question && make test)
(cd 1462-course-schedule-iv/v2-transitive-closure && make test)
```

**1463. Cherry Pickup II**

```bash
(cd 1463-cherry-pickup-ii/v1-recursion-with-memory && make test)
(cd 1463-cherry-pickup-ii/v2-row-by-row-for-both-robots && make test)
```

**1464. Maximum Product of Two Elements in an Array**

```bash
(cd 1464-maximum-product-of-two-elements-in-an-array/v1-all-pairs && make test)
(cd 1464-maximum-product-of-two-elements-in-an-array/v2-sort && make test)
(cd 1464-maximum-product-of-two-elements-in-an-array/v3-track-the-two-largest && make test)
```

**1465. Maximum Area of a Piece of Cake After Horizontal and Vertical Cuts**

```bash
(cd 1465-maximum-area-of-a-piece-of-cake-after-horizontal-and-vertical-cuts/v1-look-at-every-piece && make test)
(cd 1465-maximum-area-of-a-piece-of-cake-after-horizontal-and-vertical-cuts/v2-largest-gap-in-each-direction && make test)
```

**1466. Reorder Routes to Make All Paths Lead to the City Zero**

```bash
(cd 1466-reorder-routes-to-make-all-paths-lead-to-the-city-zero/v1-repeated-passes-over-the-roads && make test)
(cd 1466-reorder-routes-to-make-all-paths-lead-to-the-city-zero/v2-dfs-from-city-0-counting-outward-roads && make test)
```

**1470. Shuffle the Array**

```bash
(cd 1470-shuffle-the-array/v1-interleave-halves && make test)
(cd 1470-shuffle-the-array/v2-two-numbers-in-one-place && make test)
```

**1472. Design Browser History**

```bash
(cd 1472-design-browser-history/v1-two-stacks && make test)
(cd 1472-design-browser-history/v2-array-with-two-bounds && make test)
```

**1475. Final Prices With a Special Discount in a Shop**

```bash
(cd 1475-final-prices-with-a-special-discount-in-a-shop/v1-look-ahead-for-each-price && make test)
(cd 1475-final-prices-with-a-special-discount-in-a-shop/v2-next-smaller-or-equal-with-a-stack && make test)
```

**1478. Allocate Mailboxes**

```bash
(cd 1478-allocate-mailboxes/v1-try-all-groups && make test)
(cd 1478-allocate-mailboxes/v2-groups-of-neighbouring-houses && make test)
```

**1480. Running Sum of 1d Array**

```bash
(cd 1480-running-sum-of-1d-array/v1-add-from-the-beginning-each-time && make test)
(cd 1480-running-sum-of-1d-array/v2-prefix-sums && make test)
```

**1481. Least Number of Unique Integers after K Removals**

```bash
(cd 1481-least-number-of-unique-integers-after-k-removals/v1-sort-the-counts && make test)
(cd 1481-least-number-of-unique-integers-after-k-removals/v2-remove-rare-values-first-with-buckets && make test)
```

**1482. Minimum Number of Days to Make m Bouquets**

```bash
(cd 1482-minimum-number-of-days-to-make-m-bouquets/v1-try-the-bloom-days-in-order && make test)
(cd 1482-minimum-number-of-days-to-make-m-bouquets/v2-binary-search-on-the-day && make test)
```

**1488. Avoid Flood in The City**

```bash
(cd 1488-avoid-flood-in-the-city/v1-scan-for-a-dry-day && make test)
(cd 1488-avoid-flood-in-the-city/v2-sorted-array-of-dry-days && make test)
```

**1491. Average Salary Excluding the Minimum and Maximum Salary**

```bash
(cd 1491-average-salary-excluding-the-minimum-and-maximum-salary/v1-sort-first && make test)
(cd 1491-average-salary-excluding-the-minimum-and-maximum-salary/v2-single-pass && make test)
```

**1492. The kth Factor of n**

```bash
(cd 1492-the-kth-factor-of-n/v1-test-all-numbers && make test)
(cd 1492-the-kth-factor-of-n/v2-factors-in-pairs-up-to-the-root && make test)
```

**1493. Longest Subarray of 1's After Deleting One Element**

```bash
(cd 1493-longest-subarray-of-1s-after-deleting-one-element/v1-ones-on-both-sides && make test)
(cd 1493-longest-subarray-of-1s-after-deleting-one-element/v2-sliding-window-with-one-zero && make test)
```

**1498. Number of Subsequences That Satisfy the Given Sum Condition**

```bash
(cd 1498-number-of-subsequences-that-satisfy-the-given-sum-condition/v1-fixed-smallest-number && make test)
(cd 1498-number-of-subsequences-that-satisfy-the-given-sum-condition/v2-sort-two-pointers-powers-of-two && make test)
```

**1502. Can Make Arithmetic Progression From Sequence**

```bash
(cd 1502-can-make-arithmetic-progression-from-sequence/v1-sort-and-compare && make test)
(cd 1502-can-make-arithmetic-progression-from-sequence/v2-put-each-number-at-its-place && make test)
```

**1512. Number of Good Pairs**

```bash
(cd 1512-number-of-good-pairs/v1-compare-all-pairs && make test)
(cd 1512-number-of-good-pairs/v2-running-counts && make test)
```

**1514. Path with Maximum Probability**

```bash
(cd 1514-path-with-maximum-probability/v1-repeated-passes-over-the-edges && make test)
(cd 1514-path-with-maximum-probability/v2-dijkstra-with-a-max-heap && make test)
```

**1518. Water Bottles**

```bash
(cd 1518-water-bottles/v1-simulate-the-exchanges && make test)
(cd 1518-water-bottles/v2-each-exchange-costs-x-1-bottles && make test)
```

**1523. Count Odd Numbers in an Interval Range**

```bash
(cd 1523-count-odd-numbers-in-an-interval-range/v1-count-one-by-one && make test)
(cd 1523-count-odd-numbers-in-an-interval-range/v2-prefix-count-formula && make test)
```

**1524. Number of Sub-arrays With Odd Sum**

```bash
(cd 1524-number-of-sub-arrays-with-odd-sum/v1-add-up-from-each-start && make test)
(cd 1524-number-of-sub-arrays-with-odd-sum/v2-count-prefix-parities && make test)
```

**1526. Minimum Number of Increments on Subarrays to Form a Target Array**

```bash
(cd 1526-minimum-number-of-increments-on-subarrays-to-form-a-target-array/v1-divide-at-the-minimum && make test)
(cd 1526-minimum-number-of-increments-on-subarrays-to-form-a-target-array/v2-sum-of-all-rises && make test)
```

**1534. Count Good Triplets**

```bash
(cd 1534-count-good-triplets/v1-three-loops && make test)
(cd 1534-count-good-triplets/v2-prefix-counts-for-the-first-element && make test)
```

**1537. Get the Maximum Score**

```bash
(cd 1537-get-the-maximum-score/v1-recursion-from-each-position && make test)
(cd 1537-get-the-maximum-score/v2-best-of-the-parts-between-common-values && make test)
```

**1539. Kth Missing Positive Number**

```bash
(cd 1539-kth-missing-positive-number/v1-push-the-answer-up && make test)
(cd 1539-kth-missing-positive-number/v2-binary-search-on-missing-counts && make test)
```

**1541. Minimum Insertions to Balance a Parentheses String**

```bash
(cd 1541-minimum-insertions-to-balance-a-parentheses-string/v1-stack-of-open-brackets && make test)
(cd 1541-minimum-insertions-to-balance-a-parentheses-string/v2-count-the-missing-brackets && make test)
```

**1544. Make The String Great**

```bash
(cd 1544-make-the-string-great/v1-remove-one-pair-after-the-other && make test)
(cd 1544-make-the-string-great/v2-stack-of-letters && make test)
```

**1547. Minimum Cost to Cut a Stick**

```bash
(cd 1547-minimum-cost-to-cut-a-stick/v1-try-every-order && make test)
(cd 1547-minimum-cost-to-cut-a-stick/v2-dp-over-pieces-between-cuts && make test)
```

**1550. Three Consecutive Odds**

```bash
(cd 1550-three-consecutive-odds/v1-test-each-group-of-three && make test)
(cd 1550-three-consecutive-odds/v2-count-the-current-run && make test)
```

**1552. Magnetic Force Between Two Balls**

```bash
(cd 1552-magnetic-force-between-two-balls/v1-try-every-distance-downwards && make test)
(cd 1552-magnetic-force-between-two-balls/v2-binary-search-on-the-distance && make test)
```

**1557. Minimum Number of Vertices to Reach All Nodes**

```bash
(cd 1557-minimum-number-of-vertices-to-reach-all-nodes/v1-search-an-incoming-edge && make test)
(cd 1557-minimum-number-of-vertices-to-reach-all-nodes/v2-vertices-without-incoming-edges && make test)
```

**1559. Detect Cycles in 2D Grid**

```bash
(cd 1559-detect-cycles-in-2d-grid/v1-depth-first-search-with-the-previous-cell && make test)
(cd 1559-detect-cycles-in-2d-grid/v2-union-with-right-and-lower-neighbour && make test)
```

**1572. Matrix Diagonal Sum**

```bash
(cd 1572-matrix-diagonal-sum/v1-look-at-all-cells && make test)
(cd 1572-matrix-diagonal-sum/v2-one-pass-over-rows && make test)
```

**1574. Shortest Subarray to be Removed to Make Array Sorted**

```bash
(cd 1574-shortest-subarray-to-be-removed-to-make-array-sorted/v1-binary-search-in-the-sorted-end && make test)
(cd 1574-shortest-subarray-to-be-removed-to-make-array-sorted/v2-join-a-prefix-and-a-suffix && make test)
```

**1584. Min Cost to Connect All Points**

```bash
(cd 1584-min-cost-to-connect-all-points/v1-sort-all-connections && make test)
(cd 1584-min-cost-to-connect-all-points/v2-prim-s-algorithm-dense-o-n && make test)
```

**1588. Sum of All Odd Length Subarrays**

```bash
(cd 1588-sum-of-all-odd-length-subarrays/v1-prefix-sums-over-every-odd-length && make test)
(cd 1588-sum-of-all-odd-length-subarrays/v2-contribution-counting && make test)
```

**1590. Make Sum Divisible by P**

```bash
(cd 1590-make-sum-divisible-by-p/v1-try-all-parts-by-length && make test)
(cd 1590-make-sum-divisible-by-p/v2-last-position-of-each-remainder && make test)
```

**1603. Design Parking System**

```bash
(cd 1603-design-parking-system/v1-keep-the-parked-cars && make test)
(cd 1603-design-parking-system/v2-one-counter-per-size && make test)
```

**1604. Alert Using Same Key-Card Three or More Times in a One Hour Period**

```bash
(cd 1604-alert-using-same-key-card-three-or-more-times-in-a-one-hour-period/v1-sort-all-records-together && make test)
(cd 1604-alert-using-same-key-card-three-or-more-times-in-a-one-hour-period/v2-sort-the-times-of-each-person && make test)
```

**1606. Find Servers That Handled Most Number of Requests**

```bash
(cd 1606-find-servers-that-handled-most-number-of-requests/v1-ask-one-server-after-another && make test)
(cd 1606-find-servers-that-handled-most-number-of-requests/v2-two-heaps && make test)
```

**1608. Special Array With X Elements Greater Than or Equal X**

```bash
(cd 1608-special-array-with-x-elements-greater-than-or-equal-x/v1-try-each-x && make test)
(cd 1608-special-array-with-x-elements-greater-than-or-equal-x/v2-sort-and-compare && make test)
(cd 1608-special-array-with-x-elements-greater-than-or-equal-x/v3-count-from-the-right && make test)
```

**1609. Even Odd Tree**

```bash
(cd 1609-even-odd-tree/v1-level-order-checks && make test)
(cd 1609-even-odd-tree/v2-depth-first-search && make test)
```

**1610. Maximum Number of Visible Points**

```bash
(cd 1610-maximum-number-of-visible-points/v1-start-at-every-point && make test)
(cd 1610-maximum-number-of-visible-points/v2-sort-angles-and-slide-around && make test)
```

**1611. Minimum One Bit Operations to Make Integers Zero**

```bash
(cd 1611-minimum-one-bit-operations-to-make-integers-zero/v1-recursion-over-the-highest-bit && make test)
(cd 1611-minimum-one-bit-operations-to-make-integers-zero/v2-position-in-the-gray-code && make test)
```

**1614. Maximum Nesting Depth of the Parentheses**

```bash
(cd 1614-maximum-nesting-depth-of-the-parentheses/v1-remove-inner-pairs-in-rounds && make test)
(cd 1614-maximum-nesting-depth-of-the-parentheses/v2-count-open-brackets && make test)
```

**1626. Best Team With No Conflicts**

```bash
(cd 1626-best-team-with-no-conflicts/v1-look-at-all-earlier-players && make test)
(cd 1626-best-team-with-no-conflicts/v2-prefix-maxima-in-a-fenwick-tree && make test)
```

**1631. Path With Minimum Effort**

```bash
(cd 1631-path-with-minimum-effort/v1-binary-search-with-a-flood && make test)
(cd 1631-path-with-minimum-effort/v2-dijkstra-on-the-max-edge && make test)
```

**1636. Sort Array by Increasing Frequency**

```bash
(cd 1636-sort-array-by-increasing-frequency/v1-repeatedly-pick-the-rarest && make test)
(cd 1636-sort-array-by-increasing-frequency/v2-sort-by-count-then-value && make test)
```

**1639. Number of Ways to Form a Target String Given a Dictionary**

```bash
(cd 1639-number-of-ways-to-form-a-target-string-given-a-dictionary/v1-memoized-recursion && make test)
(cd 1639-number-of-ways-to-form-a-target-string-given-a-dictionary/v2-column-counts-and-one-row && make test)
```

**1642. Furthest Building You Can Reach**

```bash
(cd 1642-furthest-building-you-can-reach/v1-binary-search-on-the-distance && make test)
(cd 1642-furthest-building-you-can-reach/v2-ladders-for-the-largest-climbs && make test)
```

**1647. Minimum Deletions to Make Character Frequencies Unique**

```bash
(cd 1647-minimum-deletions-to-make-character-frequencies-unique/v1-set-of-used-frequencies && make test)
(cd 1647-minimum-deletions-to-make-character-frequencies-unique/v2-sorted-frequencies-with-a-limit && make test)
```

**1648. Sell Diminishing-Valued Colored Balls**

```bash
(cd 1648-sell-diminishing-valued-colored-balls/v1-sell-one-ball-at-a-time && make test)
(cd 1648-sell-diminishing-valued-colored-balls/v2-binary-search-on-the-last-price && make test)
(cd 1648-sell-diminishing-valued-colored-balls/v3-lower-the-highest-level && make test)
```

**1652. Defuse the Bomb**

```bash
(cd 1652-defuse-the-bomb/v1-add-up-every-window && make test)
(cd 1652-defuse-the-bomb/v2-circular-window && make test)
```

**1653. Minimum Deletions to Make String Balanced**

```bash
(cd 1653-minimum-deletions-to-make-string-balanced/v1-try-every-border && make test)
(cd 1653-minimum-deletions-to-make-string-balanced/v2-prefix-and-suffix-counts && make test)
(cd 1653-minimum-deletions-to-make-string-balanced/v3-delete-this-a-or-all-b-before-it && make test)
```

**1657. Determine if Two Strings Are Close**

```bash
(cd 1657-determine-if-two-strings-are-close/v1-pair-up-the-counts && make test)
(cd 1657-determine-if-two-strings-are-close/v2-letter-set-sorted-counts && make test)
```

**1658. Minimum Operations to Reduce X to Zero**

```bash
(cd 1658-minimum-operations-to-reduce-x-to-zero/v1-look-up-the-matching-start && make test)
(cd 1658-minimum-operations-to-reduce-x-to-zero/v2-longest-middle-window && make test)
```

**1664. Ways to Make a Fair Array**

```bash
(cd 1664-ways-to-make-a-fair-array/v1-remove-and-add-up && make test)
(cd 1664-ways-to-make-a-fair-array/v2-sides-swap-after-the-removal && make test)
```

**1665. Minimum Initial Energy to Finish Tasks**

```bash
(cd 1665-minimum-initial-energy-to-finish-tasks/v1-backwards-from-the-last-task && make test)
(cd 1665-minimum-initial-energy-to-finish-tasks/v2-largest-reserve-first && make test)
```

**1668. Maximum Repeating Substring**

```bash
(cd 1668-maximum-repeating-substring/v1-append-and-search && make test)
(cd 1668-maximum-repeating-substring/v2-kmp-and-run-lengths && make test)
```

**1669. Merge In Between Linked Lists**

```bash
(cd 1669-merge-in-between-linked-lists/v1-rebuild-from-arrays && make test)
(cd 1669-merge-in-between-linked-lists/v2-relink-two-borders && make test)
```

**1672. Richest Customer Wealth**

```bash
(cd 1672-richest-customer-wealth/v1-store-all-totals && make test)
(cd 1672-richest-customer-wealth/v2-row-sums && make test)
```

**1674. Minimum Moves to Make Array Complementary**

```bash
(cd 1674-minimum-moves-to-make-array-complementary/v1-test-every-target-sum && make test)
(cd 1674-minimum-moves-to-make-array-complementary/v2-difference-array-over-the-target-sum && make test)
```

**1679. Max Number of K-Sum Pairs**

```bash
(cd 1679-max-number-of-k-sum-pairs/v1-search-a-partner-each-time && make test)
(cd 1679-max-number-of-k-sum-pairs/v2-sort-and-close-in && make test)
(cd 1679-max-number-of-k-sum-pairs/v3-hash-map-of-waiting-numbers && make test)
```

**1689. Partitioning Into Minimum Number Of Deci-Binary Numbers**

```bash
(cd 1689-partitioning-into-minimum-number-of-deci-binary-numbers/v1-subtract-the-numbers-really && make test)
(cd 1689-partitioning-into-minimum-number-of-deci-binary-numbers/v2-largest-digit && make test)
```

**1695. Maximum Erasure Value**

```bash
(cd 1695-maximum-erasure-value/v1-start-at-every-index && make test)
(cd 1695-maximum-erasure-value/v2-jump-with-last-positions && make test)
(cd 1695-maximum-erasure-value/v3-longest-window-without-repetition-by-sum && make test)
```

**1696. Jump Game VI**

```bash
(cd 1696-jump-game-vi/v1-plain-dp && make test)
(cd 1696-jump-game-vi/v2-max-heap && make test)
(cd 1696-jump-game-vi/v3-monotonic-deque && make test)
```

**1700. Number of Students Unable to Eat Lunch**

```bash
(cd 1700-number-of-students-unable-to-eat-lunch/v1-simulate-the-queue && make test)
(cd 1700-number-of-students-unable-to-eat-lunch/v2-count-preferences && make test)
```

**1703. Minimum Adjacent Swaps for K Consecutive Ones**

```bash
(cd 1703-minimum-adjacent-swaps-for-k-consecutive-ones/v1-add-up-every-window && make test)
(cd 1703-minimum-adjacent-swaps-for-k-consecutive-ones/v2-median-with-prefix-sums && make test)
```

**1710. Maximum Units on a Truck**

```bash
(cd 1710-maximum-units-on-a-truck/v1-sort-the-box-types && make test)
(cd 1710-maximum-units-on-a-truck/v2-greedy-by-units-per-box && make test)
```

**1711. Count Good Meals**

```bash
(cd 1711-count-good-meals/v1-test-all-pairs && make test)
(cd 1711-count-good-meals/v2-look-up-every-power-of-two && make test)
```

**1716. Calculate Money in Leetcode Bank**

```bash
(cd 1716-calculate-money-in-leetcode-bank/v1-day-by-day && make test)
(cd 1716-calculate-money-in-leetcode-bank/v2-sums-of-weeks-and-days && make test)
```

**1717. Maximum Score From Removing Substrings**

```bash
(cd 1717-maximum-score-from-removing-substrings/v1-two-passes-with-a-stack && make test)
(cd 1717-maximum-score-from-removing-substrings/v2-two-counters && make test)
```

**1718. Construct the Lexicographically Largest Valid Sequence**

```bash
(cd 1718-construct-the-lexicographically-largest-valid-sequence/v1-generate-all-and-compare && make test)
(cd 1718-construct-the-lexicographically-largest-valid-sequence/v2-largest-number-first && make test)
```

**1721. Swapping Nodes in a Linked List**

```bash
(cd 1721-swapping-nodes-in-a-linked-list/v1-nodes-in-an-array && make test)
(cd 1721-swapping-nodes-in-a-linked-list/v2-two-pointers-swap-values && make test)
```

**1723. Find Minimum Time to Finish All Jobs**

```bash
(cd 1723-find-minimum-time-to-finish-all-jobs/v1-assign-job-by-job && make test)
(cd 1723-find-minimum-time-to-finish-all-jobs/v2-split-off-one-worker-s-jobs && make test)
```

**1727. Largest Submatrix With Rearrangements**

```bash
(cd 1727-largest-submatrix-with-rearrangements/v1-sort-the-heights-of-each-row && make test)
(cd 1727-largest-submatrix-with-rearrangements/v2-keep-the-columns-ordered-by-height && make test)
```

**1732. Find the Highest Altitude**

```bash
(cd 1732-find-the-highest-altitude/v1-store-all-altitudes && make test)
(cd 1732-find-the-highest-altitude/v2-running-sum && make test)
```

**1743. Restore the Array From Adjacent Pairs**

```bash
(cd 1743-restore-the-array-from-adjacent-pairs/v1-grow-the-chain-from-the-middle && make test)
(cd 1743-restore-the-array-from-adjacent-pairs/v2-walk-from-an-end && make test)
```

**1749. Maximum Absolute Sum of Any Subarray**

```bash
(cd 1749-maximum-absolute-sum-of-any-subarray/v1-extend-from-each-start && make test)
(cd 1749-maximum-absolute-sum-of-any-subarray/v2-kadane-in-both-directions && make test)
(cd 1749-maximum-absolute-sum-of-any-subarray/v3-highest-minus-lowest-prefix && make test)
```

**1751. Maximum Number of Events That Can Be Attended II**

```bash
(cd 1751-maximum-number-of-events-that-can-be-attended-ii/v1-take-or-skip-without-memory && make test)
(cd 1751-maximum-number-of-events-that-can-be-attended-ii/v2-sort-by-end-day-binary-search && make test)
```

**1752. Check if Array Is Sorted and Rotated**

```bash
(cd 1752-check-if-array-is-sorted-and-rotated/v1-try-every-rotation && make test)
(cd 1752-check-if-array-is-sorted-and-rotated/v2-count-the-drops && make test)
```

**1758. Minimum Changes To Make Alternating Binary String**

```bash
(cd 1758-minimum-changes-to-make-alternating-binary-string/v1-dp-over-the-last-digit && make test)
(cd 1758-minimum-changes-to-make-alternating-binary-string/v2-count-differences-to-one-pattern && make test)
```

**1760. Minimum Limit of Balls in a Bag**

```bash
(cd 1760-minimum-limit-of-balls-in-a-bag/v1-split-the-bag-with-the-largest-parts && make test)
(cd 1760-minimum-limit-of-balls-in-a-bag/v2-search-the-largest-bag-size && make test)
```

**1768. Merge Strings Alternately**

```bash
(cd 1768-merge-strings-alternately/v1-alternating-pointers && make test)
(cd 1768-merge-strings-alternately/v2-one-index-for-both && make test)
```

**1769. Minimum Number of Operations to Move All Balls to Each Box**

```bash
(cd 1769-minimum-number-of-operations-to-move-all-balls-to-each-box/v1-add-up-all-distances && make test)
(cd 1769-minimum-number-of-operations-to-move-all-balls-to-each-box/v2-cost-grows-by-the-number-of-balls && make test)
```

**1781. Sum of Beauty of All Substrings**

```bash
(cd 1781-sum-of-beauty-of-all-substrings/v1-count-every-substring-again && make test)
(cd 1781-sum-of-beauty-of-all-substrings/v2-extend-each-substring && make test)
```

**1791. Find Center of Star Graph**

```bash
(cd 1791-find-center-of-star-graph/v1-count-the-edges-of-each-node && make test)
(cd 1791-find-center-of-star-graph/v2-compare-two-edges && make test)
```

**1792. Maximum Average Pass Ratio**

```bash
(cd 1792-maximum-average-pass-ratio/v1-compare-all-classes-each-time && make test)
(cd 1792-maximum-average-pass-ratio/v2-heap-by-gain && make test)
```

**1796. Second Largest Digit in a String**

```bash
(cd 1796-second-largest-digit-in-a-string/v1-mark-the-digits && make test)
(cd 1796-second-largest-digit-in-a-string/v2-keep-the-two-largest && make test)
```

**1797. Design Authentication Manager**

```bash
(cd 1797-design-authentication-manager/v1-check-every-token-on-count && make test)
(cd 1797-design-authentication-manager/v2-expiry-order-with-a-linked-queue && make test)
```

**1800. Maximum Ascending Subarray Sum**

```bash
(cd 1800-maximum-ascending-subarray-sum/v1-extend-from-each-start && make test)
(cd 1800-maximum-ascending-subarray-sum/v2-restart-when-the-values-stop-rising && make test)
```

**1801. Number of Orders in the Backlog**

```bash
(cd 1801-number-of-orders-in-the-backlog/v1-search-a-list && make test)
(cd 1801-number-of-orders-in-the-backlog/v2-two-heaps && make test)
```

**1802. Maximum Value at a Given Index in a Bounded Array**

```bash
(cd 1802-maximum-value-at-a-given-index-in-a-bounded-array/v1-raise-layer-by-layer && make test)
(cd 1802-maximum-value-at-a-given-index-in-a-bounded-array/v2-search-the-peak-value && make test)
```

**1814. Count Nice Pairs in an Array**

```bash
(cd 1814-count-nice-pairs-in-an-array/v1-test-all-pairs && make test)
(cd 1814-count-nice-pairs-in-an-array/v2-separate-both-sides && make test)
```

**1823. Find the Winner of the Circular Game**

```bash
(cd 1823-find-the-winner-of-the-circular-game/v1-simulate-with-a-queue && make test)
(cd 1823-find-the-winner-of-the-circular-game/v2-josephus-formula && make test)
```

**1824. Minimum Sideway Jumps**

```bash
(cd 1824-minimum-sideway-jumps/v1-greedy-jump-only-when-blocked && make test)
(cd 1824-minimum-sideway-jumps/v2-three-running-costs && make test)
```

**1827. Minimum Operations to Make the Array Increasing**

```bash
(cd 1827-minimum-operations-to-make-the-array-increasing/v1-compute-the-final-value-directly && make test)
(cd 1827-minimum-operations-to-make-the-array-increasing/v2-raise-only-what-is-necessary && make test)
```

**1832. Check if the Sentence Is Pangram**

```bash
(cd 1832-check-if-the-sentence-is-pangram/v1-search-each-letter && make test)
(cd 1832-check-if-the-sentence-is-pangram/v2-one-bit-per-letter && make test)
```

**1833. Maximum Ice Cream Bars**

```bash
(cd 1833-maximum-ice-cream-bars/v1-sort-the-prices && make test)
(cd 1833-maximum-ice-cream-bars/v2-counting-sort && make test)
```

**1834. Single-Threaded CPU**

```bash
(cd 1834-single-threaded-cpu/v1-scan-all-tasks-each-time && make test)
(cd 1834-single-threaded-cpu/v2-sort-by-arrival-heap-by-duration && make test)
```

**1838. Frequency of the Most Frequent Element**

```bash
(cd 1838-frequency-of-the-most-frequent-element/v1-raise-to-each-number && make test)
(cd 1838-frequency-of-the-most-frequent-element/v2-sort-sliding-window && make test)
```

**1839. Longest Substring Of All Vowels in Order**

```bash
(cd 1839-longest-substring-of-all-vowels-in-order/v1-expect-the-vowels-one-after-another && make test)
(cd 1839-longest-substring-of-all-vowels-in-order/v2-count-length-and-kinds && make test)
```

**1840. Maximum Building Height**

```bash
(cd 1840-maximum-building-height/v1-compare-all-limits-with-each-other && make test)
(cd 1840-maximum-building-height/v2-two-passes-over-the-limits && make test)
```

**1854. Maximum Population Year**

```bash
(cd 1854-maximum-population-year/v1-count-for-each-birth-year && make test)
(cd 1854-maximum-population-year/v2-births-and-deaths-per-year && make test)
```

**1857. Largest Color Value in a Directed Graph**

```bash
(cd 1857-largest-color-value-in-a-directed-graph/v1-depth-first-search-with-memory && make test)
(cd 1857-largest-color-value-in-a-directed-graph/v2-topological-order-with-26-counters && make test)
```

**1861. Rotating the Box**

```bash
(cd 1861-rotating-the-box/v1-rotate-then-let-stones-fall && make test)
(cd 1861-rotating-the-box/v2-write-each-stone-where-it-lands && make test)
```

**1863. Sum of All Subset XOR Totals**

```bash
(cd 1863-sum-of-all-subset-xor-totals/v1-take-or-leave && make test)
(cd 1863-sum-of-all-subset-xor-totals/v2-each-bit-counts-in-half-of-the-subsets && make test)
```

**1865. Finding Pairs With a Certain Sum**

```bash
(cd 1865-finding-pairs-with-a-certain-sum/v1-compare-all-pairs && make test)
(cd 1865-finding-pairs-with-a-certain-sum/v2-count-the-values-of-the-larger-array && make test)
```

**1876. Substrings of Size Three with Distinct Characters**

```bash
(cd 1876-substrings-of-size-three-with-distinct-characters/v1-window-with-letter-counts && make test)
(cd 1876-substrings-of-size-three-with-distinct-characters/v2-compare-three-letters && make test)
```

**1877. Minimize Maximum Pair Sum in Array**

```bash
(cd 1877-minimize-maximum-pair-sum-in-array/v1-counting-sort && make test)
(cd 1877-minimize-maximum-pair-sum-in-array/v2-smallest-with-largest && make test)
```

**1878. Get Biggest Three Rhombus Sums in a Grid**

```bash
(cd 1878-get-biggest-three-rhombus-sums-in-a-grid/v1-walk-around-each-rhombus && make test)
(cd 1878-get-biggest-three-rhombus-sums-in-a-grid/v2-diagonal-prefix-sums && make test)
```

**1882. Process Tasks Using Servers**

```bash
(cd 1882-process-tasks-using-servers/v1-look-at-all-servers && make test)
(cd 1882-process-tasks-using-servers/v2-two-heaps && make test)
```

**1886. Determine Whether Matrix Can Be Obtained By Rotation**

```bash
(cd 1886-determine-whether-matrix-can-be-obtained-by-rotation/v1-rotate-and-compare && make test)
(cd 1886-determine-whether-matrix-can-be-obtained-by-rotation/v2-four-comparisons-at-once && make test)
```

**1888. Minimum Number of Flips to Make the Binary String Alternating**

```bash
(cd 1888-minimum-number-of-flips-to-make-the-binary-string-alternating/v1-count-for-each-rotation && make test)
(cd 1888-minimum-number-of-flips-to-make-the-binary-string-alternating/v2-rotate-the-counter-not-the-string && make test)
```

**1901. Find a Peak Element II**

```bash
(cd 1901-find-a-peak-element-ii/v1-climb-to-a-larger-neighbour && make test)
(cd 1901-find-a-peak-element-ii/v2-binary-search-over-the-columns && make test)
```

**1903. Largest Odd Number in String**

```bash
(cd 1903-largest-odd-number-in-string/v1-test-all-substrings && make test)
(cd 1903-largest-odd-number-in-string/v2-last-odd-digit && make test)
```

**1910. Remove All Occurrences of a Substring**

```bash
(cd 1910-remove-all-occurrences-of-a-substring/v1-search-and-cut && make test)
(cd 1910-remove-all-occurrences-of-a-substring/v2-kmp-state-on-a-stack && make test)
```

**1920. Build Array from Permutation**

```bash
(cd 1920-build-array-from-permutation/v1-new-array && make test)
(cd 1920-build-array-from-permutation/v2-two-values-in-one-cell && make test)
```

**1922. Count Good Numbers**

```bash
(cd 1922-count-good-numbers/v1-multiply-place-by-place && make test)
(cd 1922-count-good-numbers/v2-fast-exponentiation && make test)
```

**1925. Count Square Sum Triples**

```bash
(cd 1925-count-square-sum-triples/v1-two-pointers-for-each-c && make test)
(cd 1925-count-square-sum-triples/v2-compute-c-from-a-and-b && make test)
```

**1926. Nearest Exit from Entrance in Maze**

```bash
(cd 1926-nearest-exit-from-entrance-in-maze/v1-search-from-all-exits && make test)
(cd 1926-nearest-exit-from-entrance-in-maze/v2-bfs-from-the-entrance && make test)
```

**1928. Minimum Cost to Reach Destination in Time**

```bash
(cd 1928-minimum-cost-to-reach-destination-in-time/v1-dp-over-time && make test)
(cd 1928-minimum-cost-to-reach-destination-in-time/v2-dijkstra-by-cost-pruned-by-time && make test)
```

**1929. Concatenation of Array**

```bash
(cd 1929-concatenation-of-array/v1-write-both-copies && make test)
(cd 1929-concatenation-of-array/v2-copy-whole-blocks && make test)
```

**1930. Unique Length-3 Palindromic Subsequences**

```bash
(cd 1930-unique-length-3-palindromic-subsequences/v1-first-and-last-occurrence && make test)
(cd 1930-unique-length-3-palindromic-subsequences/v2-letters-on-both-sides && make test)
```

**1931. Painting a Grid With Three Different Colors**

```bash
(cd 1931-painting-a-grid-with-three-different-colors/v1-cell-by-cell-with-a-profile && make test)
(cd 1931-painting-a-grid-with-three-different-colors/v2-one-column-at-a-time && make test)
```

**1944. Number of Visible People in a Queue**

```bash
(cd 1944-number-of-visible-people-in-a-queue/v1-look-right-from-everyone && make test)
(cd 1944-number-of-visible-people-in-a-queue/v2-monotonic-stack-from-the-right && make test)
```

**1948. Delete Duplicate Folders in System**

```bash
(cd 1948-delete-duplicate-folders-in-system/v1-write-out-whole-subtrees && make test)
(cd 1948-delete-duplicate-folders-in-system/v2-number-the-shapes && make test)
```

**1963. Minimum Number of Swaps to Make the String Balanced**

```bash
(cd 1963-minimum-number-of-swaps-to-make-the-string-balanced/v1-perform-the-swaps && make test)
(cd 1963-minimum-number-of-swaps-to-make-the-string-balanced/v2-count-unmatched-brackets && make test)
```

**1967. Number of Strings That Appear as Substrings in Word**

```bash
(cd 1967-number-of-strings-that-appear-as-substrings-in-word/v1-search-each-pattern && make test)
(cd 1967-number-of-strings-that-appear-as-substrings-in-word/v2-aho-corasick-automaton && make test)
```

**1971. Find if Path Exists in Graph**

```bash
(cd 1971-find-if-path-exists-in-graph/v1-breadth-first-search && make test)
(cd 1971-find-if-path-exists-in-graph/v2-union-find && make test)
```

**1975. Maximum Matrix Sum**

```bash
(cd 1975-maximum-matrix-sum/v1-best-sums-for-both-parities && make test)
(cd 1975-maximum-matrix-sum/v2-parity-of-the-negative-numbers && make test)
```

**1976. Number of Ways to Arrive at Destination**

```bash
(cd 1976-number-of-ways-to-arrive-at-destination/v1-floyd-warshall-with-counters && make test)
(cd 1976-number-of-ways-to-arrive-at-destination/v2-dijkstra-with-counters && make test)
```

**1979. Find Greatest Common Divisor of Array**

```bash
(cd 1979-find-greatest-common-divisor-of-array/v1-count-down && make test)
(cd 1979-find-greatest-common-divisor-of-array/v2-euclid-with-minimum-and-maximum && make test)
```

**1984. Minimum Difference Between Highest and Lowest of K Scores**

```bash
(cd 1984-minimum-difference-between-highest-and-lowest-of-k-scores/v1-try-all-lowest-and-highest-scores && make test)
(cd 1984-minimum-difference-between-highest-and-lowest-of-k-scores/v2-neighbours-in-sorted-order && make test)
```

**2008. Maximum Earnings From Taxi**

```bash
(cd 2008-maximum-earnings-from-taxi/v1-sort-rides-and-binary-search && make test)
(cd 2008-maximum-earnings-from-taxi/v2-dp-over-the-road && make test)
```

**2009. Minimum Number of Operations to Make Array Continuous**

```bash
(cd 2009-minimum-number-of-operations-to-make-array-continuous/v1-try-every-start && make test)
(cd 2009-minimum-number-of-operations-to-make-array-continuous/v2-keep-as-many-values-as-possible && make test)
```

**2011. Final Value of Variable After Performing Operations**

```bash
(cd 2011-final-value-of-variable-after-performing-operations/v1-compare-the-texts && make test)
(cd 2011-final-value-of-variable-after-performing-operations/v2-look-at-the-middle-character && make test)
```

**2013. Detect Squares**

```bash
(cd 2013-detect-squares/v1-opposite-corner && make test)
(cd 2013-detect-squares/v2-partners-in-the-same-column && make test)
```

**2016. Maximum Difference Between Increasing Elements**

```bash
(cd 2016-maximum-difference-between-increasing-elements/v1-compare-all-pairs && make test)
(cd 2016-maximum-difference-between-increasing-elements/v2-remember-the-smallest-so-far && make test)
```

**2024. Maximize the Confusion of an Exam**

```bash
(cd 2024-maximize-the-confusion-of-an-exam/v1-extend-from-each-start && make test)
(cd 2024-maximize-the-confusion-of-an-exam/v2-a-window-with-few-changes && make test)
```

**2028. Find Missing Observations**

```bash
(cd 2028-find-missing-observations/v1-largest-value-first && make test)
(cd 2028-find-missing-observations/v2-distribute-evenly && make test)
```

**2029. Stone Game IX**

```bash
(cd 2029-stone-game-ix/v1-play-all-games && make test)
(cd 2029-stone-game-ix/v2-only-the-remainders-count && make test)
```

**2034. Stock Price Fluctuation**

```bash
(cd 2034-stock-price-fluctuation/v1-two-heaps-with-lazy-removal && make test)
(cd 2034-stock-price-fluctuation/v2-sorted-array-of-prices-with-counters && make test)
```

**2035. Partition Array Into Two Arrays to Minimize Sum Difference**

```bash
(cd 2035-partition-array-into-two-arrays-to-minimize-sum-difference/v1-choose-n-numbers-directly && make test)
(cd 2035-partition-array-into-two-arrays-to-minimize-sum-difference/v2-meet-in-the-middle && make test)
```

**2038. Remove Colored Pieces if Both Neighbors are the Same Color**

```bash
(cd 2038-remove-colored-pieces-if-both-neighbors-are-the-same-color/v1-play-the-game && make test)
(cd 2038-remove-colored-pieces-if-both-neighbors-are-the-same-color/v2-count-the-moves-of-both && make test)
```

**2040. Kth Smallest Product of Two Sorted Arrays**

```bash
(cd 2040-kth-smallest-product-of-two-sorted-arrays/v1-sort-all-products && make test)
(cd 2040-kth-smallest-product-of-two-sorted-arrays/v2-search-the-value && make test)
```

**2043. Simple Bank System**

```bash
(cd 2043-simple-bank-system/v1-accounts-in-a-hash-map && make test)
(cd 2043-simple-bank-system/v2-validate-then-apply && make test)
```

**2044. Count Number of Maximum Bitwise-OR Subsets**

```bash
(cd 2044-count-number-of-maximum-bitwise-or-subsets/v1-all-subsets-as-bitmasks && make test)
(cd 2044-count-number-of-maximum-bitwise-or-subsets/v2-stop-when-the-maximum-is-reached && make test)
```

**2048. Next Greater Numerically Balanced Number**

```bash
(cd 2048-next-greater-numerically-balanced-number/v1-test-number-after-number && make test)
(cd 2048-next-greater-numerically-balanced-number/v2-build-only-balanced-numbers && make test)
```

**2050. Parallel Courses III**

```bash
(cd 2050-parallel-courses-iii/v1-memoized-dfs && make test)
(cd 2050-parallel-courses-iii/v2-topological-order-with-finish-times && make test)
```

**2054. Two Best Non-Overlapping Events**

```bash
(cd 2054-two-best-non-overlapping-events/v1-all-pairs && make test)
(cd 2054-two-best-non-overlapping-events/v2-best-finished-event && make test)
```

**2058. Find the Minimum and Maximum Number of Nodes Between Critical Points**

```bash
(cd 2058-find-the-minimum-and-maximum-number-of-nodes-between-critical-points/v1-collect-all-positions && make test)
(cd 2058-find-the-minimum-and-maximum-number-of-nodes-between-critical-points/v2-first-last-and-previous-point && make test)
```

**2062. Count Vowel Substrings of a String**

```bash
(cd 2062-count-vowel-substrings-of-a-string/v1-extend-from-every-start && make test)
(cd 2062-count-vowel-substrings-of-a-string/v2-last-position-of-each-vowel && make test)
```

**2065. Maximum Path Quality of a Graph**

```bash
(cd 2065-maximum-path-quality-of-a-graph/v1-walk-in-all-directions && make test)
(cd 2065-maximum-path-quality-of-a-graph/v2-walk-only-if-there-is-time-to-return && make test)
```

**2073. Time Needed to Buy Tickets**

```bash
(cd 2073-time-needed-to-buy-tickets/v1-simulate-the-queue && make test)
(cd 2073-time-needed-to-buy-tickets/v2-count-what-each-person-buys && make test)
```

**2074. Reverse Nodes in Even Length Groups**

```bash
(cd 2074-reverse-nodes-in-even-length-groups/v1-swap-values-in-an-array && make test)
(cd 2074-reverse-nodes-in-even-length-groups/v2-count-each-group-then-reverse-it && make test)
```

**2078. Two Furthest Houses With Different Colors**

```bash
(cd 2078-two-furthest-houses-with-different-colors/v1-compare-all-pairs && make test)
(cd 2078-two-furthest-houses-with-different-colors/v2-one-of-the-ends-takes-part && make test)
```

**2081. Sum of k-Mirror Numbers**

```bash
(cd 2081-sum-of-k-mirror-numbers/v1-test-every-number && make test)
(cd 2081-sum-of-k-mirror-numbers/v2-generate-decimal-palindromes && make test)
```

**2086. Minimum Number of Food Buckets to Feed the Hamsters**

```bash
(cd 2086-minimum-number-of-food-buckets-to-feed-the-hamsters/v1-count-patterns && make test)
(cd 2086-minimum-number-of-food-buckets-to-feed-the-hamsters/v2-prefer-the-bucket-on-the-right && make test)
```

**2094. Finding 3-Digit Even Numbers**

```bash
(cd 2094-finding-3-digit-even-numbers/v1-combine-all-triples && make test)
(cd 2094-finding-3-digit-even-numbers/v2-test-all-even-numbers && make test)
```

**2095. Delete the Middle Node of a Linked List**

```bash
(cd 2095-delete-the-middle-node-of-a-linked-list/v1-count-first && make test)
(cd 2095-delete-the-middle-node-of-a-linked-list/v2-slow-and-fast-pointers && make test)
```

**2096. Step-By-Step Directions From a Binary Tree Node to Another**

```bash
(cd 2096-step-by-step-directions-from-a-binary-tree-node-to-another/v1-search-with-parent-links && make test)
(cd 2096-step-by-step-directions-from-a-binary-tree-node-to-another/v2-cut-the-common-beginning && make test)
```

**2099. Find Subsequence of Length K With the Largest Sum**

```bash
(cd 2099-find-subsequence-of-length-k-with-the-largest-sum/v1-remove-the-smallest-repeatedly && make test)
(cd 2099-find-subsequence-of-length-k-with-the-largest-sum/v2-heap-with-the-k-largest && make test)
```

**2101. Detonate the Maximum Bombs**

```bash
(cd 2101-detonate-the-maximum-bombs/v1-transitive-closure && make test)
(cd 2101-detonate-the-maximum-bombs/v2-dfs-from-every-bomb && make test)
```

**2104. Sum of Subarray Ranges**

```bash
(cd 2104-sum-of-subarray-ranges/v1-extend-every-subarray && make test)
(cd 2104-sum-of-subarray-ranges/v2-contribution-as-maximum-and-minimum && make test)
```

**2108. Find First Palindromic String in the Array**

```bash
(cd 2108-find-first-palindromic-string-in-the-array/v1-compare-with-the-reversed-word && make test)
(cd 2108-find-first-palindromic-string-in-the-array/v2-two-pointer-check-per-word && make test)
```

**2115. Find All Possible Recipes from Given Supplies**

```bash
(cd 2115-find-all-possible-recipes-from-given-supplies/v1-repeat-until-nothing-changes && make test)
(cd 2115-find-all-possible-recipes-from-given-supplies/v2-topological-order && make test)
```

**2116. Check if a Parentheses String Can Be Valid**

```bash
(cd 2116-check-if-a-parentheses-string-can-be-valid/v1-two-stacks && make test)
(cd 2116-check-if-a-parentheses-string-can-be-valid/v2-range-of-possible-balances && make test)
```

**2127. Maximum Employees to Be Invited to a Meeting**

```bash
(cd 2127-maximum-employees-to-be-invited-to-a-meeting/v1-follow-the-chain-from-every-person && make test)
(cd 2127-maximum-employees-to-be-invited-to-a-meeting/v2-long-cycles-or-pairs-with-chains && make test)
```

**2130. Maximum Twin Sum of a Linked List**

```bash
(cd 2130-maximum-twin-sum-of-a-linked-list/v1-copy-the-values && make test)
(cd 2130-maximum-twin-sum-of-a-linked-list/v2-reverse-second-half && make test)
```

**2131. Longest Palindrome by Concatenating Two Letter Words**

```bash
(cd 2131-longest-palindrome-by-concatenating-two-letter-words/v1-search-a-partner && make test)
(cd 2131-longest-palindrome-by-concatenating-two-letter-words/v2-table-of-waiting-words && make test)
```

**2141. Maximum Running Time of N Computers**

```bash
(cd 2141-maximum-running-time-of-n-computers/v1-binary-search-on-the-time && make test)
(cd 2141-maximum-running-time-of-n-computers/v2-set-aside-batteries-that-are-too-large && make test)
```

**2145. Count the Hidden Sequences**

```bash
(cd 2145-count-the-hidden-sequences/v1-try-every-first-value && make test)
(cd 2145-count-the-hidden-sequences/v2-width-of-the-sequence && make test)
```

**2149. Rearrange Array Elements by Sign**

```bash
(cd 2149-rearrange-array-elements-by-sign/v1-separate-then-merge && make test)
(cd 2149-rearrange-array-elements-by-sign/v2-two-write-positions && make test)
```

**2161. Partition Array According to Given Pivot**

```bash
(cd 2161-partition-array-according-to-given-pivot/v1-three-passes && make test)
(cd 2161-partition-array-according-to-given-pivot/v2-fill-from-both-ends && make test)
```

**2163. Minimum Difference in Sums After Removal of Elements**

```bash
(cd 2163-minimum-difference-in-sums-after-removal-of-elements/v1-sort-both-sides-for-each-border && make test)
(cd 2163-minimum-difference-in-sums-after-removal-of-elements/v2-two-heaps-from-both-ends && make test)
```

**2169. Count Operations to Obtain Zero**

```bash
(cd 2169-count-operations-to-obtain-zero/v1-subtract-step-by-step && make test)
(cd 2169-count-operations-to-obtain-zero/v2-euclid-s-algorithm && make test)
```

**2176. Count Equal and Divisible Pairs in an Array**

```bash
(cd 2176-count-equal-and-divisible-pairs-in-an-array/v1-test-all-pairs && make test)
(cd 2176-count-equal-and-divisible-pairs-in-an-array/v2-group-by-common-divisor-with-k && make test)
```

**2187. Minimum Time to Complete Trips**

```bash
(cd 2187-minimum-time-to-complete-trips/v1-next-finished-trip-from-a-heap && make test)
(cd 2187-minimum-time-to-complete-trips/v2-search-the-time && make test)
```

**2193. Minimum Number of Moves to Make Palindrome**

```bash
(cd 2193-minimum-number-of-moves-to-make-palindrome/v1-really-swap && make test)
(cd 2193-minimum-number-of-moves-to-make-palindrome/v2-target-positions-and-inversions && make test)
```

**2196. Create Binary Tree From Descriptions**

```bash
(cd 2196-create-binary-tree-from-descriptions/v1-find-the-root-then-search-the-children && make test)
(cd 2196-create-binary-tree-from-descriptions/v2-map-from-value-to-node && make test)
```

**2197. Replace Non-Coprime Numbers in Array**

```bash
(cd 2197-replace-non-coprime-numbers-in-array/v1-search-from-the-beginning && make test)
(cd 2197-replace-non-coprime-numbers-in-array/v2-merge-with-the-stack-top && make test)
```

**2210. Count Hills and Valleys in an Array**

```bash
(cd 2210-count-hills-and-valleys-in-an-array/v1-search-both-neighbours && make test)
(cd 2210-count-hills-and-valleys-in-an-array/v2-remember-the-last-different-value && make test)
```

**2215. Find the Difference of Two Arrays**

```bash
(cd 2215-find-the-difference-of-two-arrays/v1-search-in-the-other-array && make test)
(cd 2215-find-the-difference-of-two-arrays/v2-two-hash-sets && make test)
```

**2226. Maximum Candies Allocated to K Children**

```bash
(cd 2226-maximum-candies-allocated-to-k-children/v1-try-every-share && make test)
(cd 2226-maximum-candies-allocated-to-k-children/v2-search-the-share && make test)
```

**2235. Add Two Integers**

```bash
(cd 2235-add-two-integers/v1-bitwise-addition && make test)
(cd 2235-add-two-integers/v2-the-plus-operator && make test)
```

**2239. Find Closest Number to Zero**

```bash
(cd 2239-find-closest-number-to-zero/v1-sort-by-distance && make test)
(cd 2239-find-closest-number-to-zero/v2-one-pass-with-two-criteria && make test)
```

**2241. Design an ATM Machine**

```bash
(cd 2241-design-an-atm-machine/v1-one-note-after-the-other && make test)
(cd 2241-design-an-atm-machine/v2-divide-by-each-note && make test)
```

**2246. Longest Path With Different Adjacent Characters**

```bash
(cd 2246-longest-path-with-different-adjacent-characters/v1-depth-first-search && make test)
(cd 2246-longest-path-with-different-adjacent-characters/v2-peel-off-the-leaves && make test)
```

**2251. Number of Flowers in Full Bloom**

```bash
(cd 2251-number-of-flowers-in-full-bloom/v1-check-every-flower-for-every-person && make test)
(cd 2251-number-of-flowers-in-full-bloom/v2-sorted-changes && make test)
(cd 2251-number-of-flowers-in-full-bloom/v3-started-minus-ended && make test)
```

**2257. Count Unguarded Cells in the Grid**

```bash
(cd 2257-count-unguarded-cells-in-the-grid/v1-rays-from-every-guard && make test)
(cd 2257-count-unguarded-cells-in-the-grid/v2-sweep-rows-and-columns && make test)
```

**2258. Escape the Spreading Fire**

```bash
(cd 2258-escape-the-spreading-fire/v1-binary-search-over-the-waiting-time && make test)
(cd 2258-escape-the-spreading-fire/v2-compare-two-arrival-times && make test)
```

**2259. Remove Digit From Number to Maximize Result**

```bash
(cd 2259-remove-digit-from-number-to-maximize-result/v1-try-all-removals && make test)
(cd 2259-remove-digit-from-number-to-maximize-result/v2-first-smaller-neighbour && make test)
```

**2264. Largest 3-Same-Digit Number in String**

```bash
(cd 2264-largest-3-same-digit-number-in-string/v1-try-999-down-to-000 && make test)
(cd 2264-largest-3-same-digit-number-in-string/v2-compare-with-the-two-before && make test)
```

**2265. Count Nodes Equal to Average of Subtree**

```bash
(cd 2265-count-nodes-equal-to-average-of-subtree/v1-compute-each-subtree-anew && make test)
(cd 2265-count-nodes-equal-to-average-of-subtree/v2-sum-and-size-from-below && make test)
```

**2269. Find the K-Beauty of a Number**

```bash
(cd 2269-find-the-k-beauty-of-a-number/v1-cut-substrings && make test)
(cd 2269-find-the-k-beauty-of-a-number/v2-cut-windows-with-modulo && make test)
```

**2270. Number of Ways to Split Array**

```bash
(cd 2270-number-of-ways-to-split-array/v1-add-up-both-sides-again && make test)
(cd 2270-number-of-ways-to-split-array/v2-running-left-sum && make test)
```

**2276. Count Integers in Intervals**

```bash
(cd 2276-count-integers-in-intervals/v1-list-of-intervals && make test)
(cd 2276-count-integers-in-intervals/v2-sorted-array-of-separate-intervals && make test)
```

**2296. Design a Text Editor**

```bash
(cd 2296-design-a-text-editor/v1-one-string-and-an-index && make test)
(cd 2296-design-a-text-editor/v2-two-stacks-around-the-cursor && make test)
```

**2300. Successful Pairs of Spells and Potions**

```bash
(cd 2300-successful-pairs-of-spells-and-potions/v1-test-all-pairs && make test)
(cd 2300-successful-pairs-of-spells-and-potions/v2-sort-binary-search && make test)
```

**2302. Count Subarrays With Score Less Than K**

```bash
(cd 2302-count-subarrays-with-score-less-than-k/v1-prefix-sums-and-binary-search && make test)
(cd 2302-count-subarrays-with-score-less-than-k/v2-shrink-while-the-score-is-too-high && make test)
```

**2303. Calculate Amount Paid in Taxes**

```bash
(cd 2303-calculate-amount-paid-in-taxes/v1-changes-of-the-rate && make test)
(cd 2303-calculate-amount-paid-in-taxes/v2-bracket-by-bracket && make test)
```

**2327. Number of People Aware of a Secret**

```bash
(cd 2327-number-of-people-aware-of-a-secret/v1-distribute-into-the-future && make test)
(cd 2327-number-of-people-aware-of-a-secret/v2-running-number-of-sharers && make test)
```

**2333. Minimum Sum of Squared Difference**

```bash
(cd 2333-minimum-sum-of-squared-difference/v1-sort-and-lower-in-levels && make test)
(cd 2333-minimum-sum-of-squared-difference/v2-lower-the-largest-differences-in-buckets && make test)
```

**2336. Smallest Number in Infinite Set**

```bash
(cd 2336-smallest-number-in-infinite-set/v1-set-of-removed-numbers && make test)
(cd 2336-smallest-number-in-infinite-set/v2-counter-min-heap-of-returned-numbers && make test)
```

**2342. Max Sum of a Pair With Equal Sum of Digits**

```bash
(cd 2342-max-sum-of-a-pair-with-equal-sum-of-digits/v1-compare-all-pairs && make test)
(cd 2342-max-sum-of-a-pair-with-equal-sum-of-digits/v2-largest-number-per-digit-sum && make test)
```

**2352. Equal Row and Column Pairs**

```bash
(cd 2352-equal-row-and-column-pairs/v1-compare-each-row-with-each-column && make test)
(cd 2352-equal-row-and-column-pairs/v2-hash-rows-look-up-columns && make test)
```

**2360. Longest Cycle in a Graph**

```bash
(cd 2360-longest-cycle-in-a-graph/v1-peel-off-nodes-without-incoming-edges && make test)
(cd 2360-longest-cycle-in-a-graph/v2-time-stamps && make test)
```

**2365. Task Scheduler II**

```bash
(cd 2365-task-scheduler-ii/v1-look-back-at-recent-tasks && make test)
(cd 2365-task-scheduler-ii/v2-remember-the-last-day-of-each-type && make test)
```

**2366. Minimum Replacements to Sort the Array**

```bash
(cd 2366-minimum-replacements-to-sort-the-array/v1-search-the-number-of-parts && make test)
(cd 2366-minimum-replacements-to-sort-the-array/v2-from-the-right-split-evenly && make test)
```

**2380. Time Needed to Rearrange a Binary String**

```bash
(cd 2380-time-needed-to-rearrange-a-binary-string/v1-replace-second-by-second && make test)
(cd 2380-time-needed-to-rearrange-a-binary-string/v2-arrival-time-of-each-one && make test)
```

**2381. Shifting Letters II**

```bash
(cd 2381-shifting-letters-ii/v1-shift-letter-by-letter && make test)
(cd 2381-shifting-letters-ii/v2-difference-array && make test)
```

**2384. Largest Palindromic Number**

```bash
(cd 2384-largest-palindromic-number/v1-sort-the-digits && make test)
(cd 2384-largest-palindromic-number/v2-pairs-outside-largest-digit-in-the-middle && make test)
```

**2385. Amount of Time for Binary Tree to Be Infected**

```bash
(cd 2385-amount-of-time-for-binary-tree-to-be-infected/v1-turn-the-tree-into-a-graph-and-run-bfs && make test)
(cd 2385-amount-of-time-for-binary-tree-to-be-infected/v2-one-dfs-with-depth-and-distance && make test)
```

**2390. Removing Stars From a String**

```bash
(cd 2390-removing-stars-from-a-string/v1-stack-via-string-buffer && make test)
(cd 2390-removing-stars-from-a-string/v2-read-from-the-end && make test)
```

**2401. Longest Nice Subarray**

```bash
(cd 2401-longest-nice-subarray/v1-extend-from-each-start && make test)
(cd 2401-longest-nice-subarray/v2-window-with-its-used-bits && make test)
```

**2402. Meeting Rooms III**

```bash
(cd 2402-meeting-rooms-iii/v1-scan-the-rooms && make test)
(cd 2402-meeting-rooms-iii/v2-two-heaps-free-and-busy-rooms && make test)
```

**2411. Smallest Subarrays With Maximum Bitwise OR**

```bash
(cd 2411-smallest-subarrays-with-maximum-bitwise-or/v1-extend-until-nothing-is-missing && make test)
(cd 2411-smallest-subarrays-with-maximum-bitwise-or/v2-next-place-of-every-bit && make test)
```

**2418. Sort the People**

```bash
(cd 2418-sort-the-people/v1-count-the-taller-people && make test)
(cd 2418-sort-the-people/v2-sort-the-indices && make test)
```

**2419. Longest Subarray With Maximum Bitwise AND**

```bash
(cd 2419-longest-subarray-with-maximum-bitwise-and/v1-and-of-all-subarrays && make test)
(cd 2419-longest-subarray-with-maximum-bitwise-and/v2-longest-run-of-the-maximum && make test)
```

**2429. Minimize XOR**

```bash
(cd 2429-minimize-xor/v1-build-from-the-top && make test)
(cd 2429-minimize-xor/v2-correct-the-number-of-ones && make test)
```

**2434. Using a Robot to Print the Lexicographically Smallest String**

```bash
(cd 2434-using-a-robot-to-print-the-lexicographically-smallest-string/v1-rescan-the-rest-every-time && make test)
(cd 2434-using-a-robot-to-print-the-lexicographically-smallest-string/v2-stack-and-smallest-letter-ahead && make test)
```

**2438. Range Product Queries of Powers**

```bash
(cd 2438-range-product-queries-of-powers/v1-multiply-the-range && make test)
(cd 2438-range-product-queries-of-powers/v2-add-the-exponents && make test)
```

**2439. Minimize Maximum of Array**

```bash
(cd 2439-minimize-maximum-of-array/v1-binary-search-over-the-maximum && make test)
(cd 2439-minimize-maximum-of-array/v2-average-of-each-prefix && make test)
```

**2441. Largest Positive Integer That Exists With Its Negative**

```bash
(cd 2441-largest-positive-integer-that-exists-with-its-negative/v1-compare-all-pairs && make test)
(cd 2441-largest-positive-integer-that-exists-with-its-negative/v2-sort-and-close-in && make test)
(cd 2441-largest-positive-integer-that-exists-with-its-negative/v3-set-of-seen-numbers && make test)
```

**2444. Count Subarrays With Fixed Bounds**

```bash
(cd 2444-count-subarrays-with-fixed-bounds/v1-running-minimum-and-maximum && make test)
(cd 2444-count-subarrays-with-fixed-bounds/v2-three-last-positions && make test)
```

**2448. Minimum Cost to Make Array Equal**

```bash
(cd 2448-minimum-cost-to-make-array-equal/v1-try-every-value-as-target && make test)
(cd 2448-minimum-cost-to-make-array-equal/v2-binary-search-on-the-slope && make test)
(cd 2448-minimum-cost-to-make-array-equal/v3-weighted-median && make test)
```

**2451. Odd String Difference**

```bash
(cd 2451-odd-string-difference/v1-group-by-differences && make test)
(cd 2451-odd-string-difference/v2-the-first-three-decide && make test)
```

**2461. Maximum Sum of Distinct Subarrays With Length K**

```bash
(cd 2461-maximum-sum-of-distinct-subarrays-with-length-k/v1-check-every-window && make test)
(cd 2461-maximum-sum-of-distinct-subarrays-with-length-k/v2-window-that-shrinks-at-duplicates && make test)
```

**2462. Total Cost to Hire K Workers**

```bash
(cd 2462-total-cost-to-hire-k-workers/v1-search-the-candidates-each-time && make test)
(cd 2462-total-cost-to-hire-k-workers/v2-two-heaps-from-both-ends && make test)
```

**2466. Count Ways To Build Good Strings**

```bash
(cd 2466-count-ways-to-build-good-strings/v1-build-every-string && make test)
(cd 2466-count-ways-to-build-good-strings/v2-dp-over-the-length && make test)
```

**2467. Most Profitable Path in a Tree**

```bash
(cd 2467-most-profitable-path-in-a-tree/v1-follow-each-leaf-upwards && make test)
(cd 2467-most-profitable-path-in-a-tree/v2-change-bob-s-nodes-first && make test)
```

**2468. Split Message Based on Limit**

```bash
(cd 2468-split-message-based-on-limit/v1-really-split-every-time && make test)
(cd 2468-split-message-based-on-limit/v2-find-the-number-of-parts-first && make test)
```

**2472. Maximum Number of Non-overlapping Palindrome Substrings**

```bash
(cd 2472-maximum-number-of-non-overlapping-palindrome-substrings/v1-dp-over-prefixes-with-a-palindrome-table && make test)
(cd 2472-maximum-number-of-non-overlapping-palindrome-substrings/v2-take-the-palindrome-that-ends-first && make test)
```

**2483. Minimum Penalty for a Shop**

```bash
(cd 2483-minimum-penalty-for-a-shop/v1-penalty-for-every-hour && make test)
(cd 2483-minimum-penalty-for-a-shop/v2-running-score && make test)
```

**2484. Count Palindromic Subsequences**

```bash
(cd 2484-count-palindromic-subsequences/v1-range-dp-by-palindrome-length && make test)
(cd 2484-count-palindromic-subsequences/v2-pairs-before-and-after-the-middle && make test)
```

**2493. Divide Nodes Into the Maximum Number of Groups**

```bash
(cd 2493-divide-nodes-into-the-maximum-number-of-groups/v1-all-distances-with-floyd-warshall && make test)
(cd 2493-divide-nodes-into-the-maximum-number-of-groups/v2-bfs-from-every-node && make test)
```

**2502. Design Memory Allocator**

```bash
(cd 2502-design-memory-allocator/v1-array-of-owners && make test)
(cd 2502-design-memory-allocator/v2-sorted-map-of-free-blocks && make test)
```

**2503. Maximum Number of Points From Grid Queries**

```bash
(cd 2503-maximum-number-of-points-from-grid-queries/v1-one-search-per-query && make test)
(cd 2503-maximum-number-of-points-from-grid-queries/v2-answer-small-queries-first && make test)
```

**2520. Count the Digits That Divide a Number**

```bash
(cd 2520-count-the-digits-that-divide-a-number/v1-count-each-digit-once && make test)
(cd 2520-count-the-digits-that-divide-a-number/v2-split-off-the-digits && make test)
```

**2523. Closest Prime Numbers in Range**

```bash
(cd 2523-closest-prime-numbers-in-range/v1-test-each-number && make test)
(cd 2523-closest-prime-numbers-in-range/v2-sieve-of-eratosthenes && make test)
```

**2529. Maximum Count of Positive Integer and Negative Integer**

```bash
(cd 2529-maximum-count-of-positive-integer-and-negative-integer/v1-count-in-one-pass && make test)
(cd 2529-maximum-count-of-positive-integer-and-negative-integer/v2-two-borders-by-binary-search && make test)
```

**2530. Maximal Score After Applying K Operations**

```bash
(cd 2530-maximal-score-after-applying-k-operations/v1-search-the-maximum && make test)
(cd 2530-maximal-score-after-applying-k-operations/v2-always-take-the-maximum && make test)
```

**2537. Count the Number of Good Subarrays**

```bash
(cd 2537-count-the-number-of-good-subarrays/v1-extend-from-every-start && make test)
(cd 2537-count-the-number-of-good-subarrays/v2-smallest-window-with-k-pairs && make test)
```

**2542. Maximum Subsequence Score**

```bash
(cd 2542-maximum-subsequence-score/v1-try-all-selections && make test)
(cd 2542-maximum-subsequence-score/v2-sort-by-nums2-min-heap-of-nums1 && make test)
```

**2544. Alternating Digit Sum**

```bash
(cd 2544-alternating-digit-sum/v1-read-the-text-from-the-left && make test)
(cd 2544-alternating-digit-sum/v2-from-the-right-without-knowing-the-length && make test)
```

**2551. Put Marbles in Bags**

```bash
(cd 2551-put-marbles-in-bags/v1-dp-over-bags && make test)
(cd 2551-put-marbles-in-bags/v2-sort-the-cut-costs && make test)
```

**2559. Count Vowel Strings in Ranges**

```bash
(cd 2559-count-vowel-strings-in-ranges/v1-count-for-every-query && make test)
(cd 2559-count-vowel-strings-in-ranges/v2-prefix-counts && make test)
```

**2560. House Robber IV**

```bash
(cd 2560-house-robber-iv/v1-dp-over-houses-and-count && make test)
(cd 2560-house-robber-iv/v2-search-the-capability && make test)
```

**2561. Rearranging Fruits**

```bash
(cd 2561-rearranging-fruits/v1-sort-both-baskets && make test)
(cd 2561-rearranging-fruits/v2-count-the-surplus-use-the-cheapest-as-helper && make test)
```

**2563. Count the Number of Fair Pairs**

```bash
(cd 2563-count-the-number-of-fair-pairs/v1-test-all-pairs && make test)
(cd 2563-count-the-number-of-fair-pairs/v2-count-pairs-below-a-limit-twice && make test)
```

**2571. Minimum Operations to Reduce an Integer to 0**

```bash
(cd 2571-minimum-operations-to-reduce-an-integer-to-0/v1-try-both-operations && make test)
(cd 2571-minimum-operations-to-reduce-an-integer-to-0/v2-greedy-on-the-last-two-bits && make test)
(cd 2571-minimum-operations-to-reduce-an-integer-to-0/v3-bits-of-n-xor-3n && make test)
```

**2574. Left and Right Sum Differences**

```bash
(cd 2574-left-and-right-sum-differences/v1-two-arrays && make test)
(cd 2574-left-and-right-sum-differences/v2-one-running-difference && make test)
```

**2591. Distribute Money to Maximum Children**

```bash
(cd 2591-distribute-money-to-maximum-children/v1-try-every-number-of-eights && make test)
(cd 2591-distribute-money-to-maximum-children/v2-give-one-dollar-then-sevens && make test)
```

**2592. Maximize Greatness of an Array**

```bash
(cd 2592-maximize-greatness-of-an-array/v1-the-largest-frequency && make test)
(cd 2592-maximize-greatness-of-an-array/v2-beat-the-smallest-open-value && make test)
```

**2594. Minimum Time to Repair Cars**

```bash
(cd 2594-minimum-time-to-repair-cars/v1-assign-one-car-after-another && make test)
(cd 2594-minimum-time-to-repair-cars/v2-search-the-time && make test)
```

**2598. Smallest Missing Non-negative Integer After Operations**

```bash
(cd 2598-smallest-missing-non-negative-integer-after-operations/v1-search-an-element-for-each-number && make test)
(cd 2598-smallest-missing-non-negative-integer-after-operations/v2-count-the-remainders && make test)
```

**2603. Collect Coins in a Tree**

```bash
(cd 2603-collect-coins-in-a-tree/v1-try-every-start && make test)
(cd 2603-collect-coins-in-a-tree/v2-trim-leaves-twice && make test)
```

**2608. Shortest Cycle in a Graph**

```bash
(cd 2608-shortest-cycle-in-a-graph/v1-leave-out-each-edge && make test)
(cd 2608-shortest-cycle-in-a-graph/v2-breadth-first-search-from-each-vertex && make test)
```

**2615. Sum of Distances**

```bash
(cd 2615-sum-of-distances/v1-compare-all-pairs && make test)
(cd 2615-sum-of-distances/v2-running-count-and-sum-per-value && make test)
```

**2616. Minimize the Maximum Difference of Pairs**

```bash
(cd 2616-minimize-the-maximum-difference-of-pairs/v1-dp-over-pairs && make test)
(cd 2616-minimize-the-maximum-difference-of-pairs/v2-search-the-difference-pair-greedily && make test)
```

**2657. Find the Prefix Common Array of Two Arrays**

```bash
(cd 2657-find-the-prefix-common-array-of-two-arrays/v1-intersect-bit-sets && make test)
(cd 2657-find-the-prefix-common-array-of-two-arrays/v2-count-numbers-seen-twice && make test)
```

**2672. Number of Adjacent Elements With the Same Color**

```bash
(cd 2672-number-of-adjacent-elements-with-the-same-color/v1-count-again-after-each-query && make test)
(cd 2672-number-of-adjacent-elements-with-the-same-color/v2-update-only-the-two-neighbours && make test)
```

**2680. Maximum OR**

```bash
(cd 2680-maximum-or/v1-prefix-and-suffix-or && make test)
(cd 2680-maximum-or/v2-bits-that-occur-more-than-once && make test)
```

**2696. Minimum String Length After Removing Substrings**

```bash
(cd 2696-minimum-string-length-after-removing-substrings/v1-replace-again-and-again && make test)
(cd 2696-minimum-string-length-after-removing-substrings/v2-stack && make test)
```

**2747. Count Zero Request Servers**

```bash
(cd 2747-count-zero-request-servers/v1-scan-all-logs-per-query && make test)
(cd 2747-count-zero-request-servers/v2-queries-in-order-of-time && make test)
```

**2751. Robot Collisions**

```bash
(cd 2751-robot-collisions/v1-resolve-neighbours-again-and-again && make test)
(cd 2751-robot-collisions/v2-stack-of-robots-moving-right && make test)
```

**2768. Number of Black Blocks**

```bash
(cd 2768-number-of-black-blocks/v1-look-at-every-block && make test)
(cd 2768-number-of-black-blocks/v2-count-only-touched-blocks && make test)
```

**2785. Sort Vowels in a String**

```bash
(cd 2785-sort-vowels-in-a-string/v1-sort-the-vowels && make test)
(cd 2785-sort-vowels-in-a-string/v2-counting-sort && make test)
```

**2791. Count Paths That Can Form a Palindrome in a Tree**

```bash
(cd 2791-count-paths-that-can-form-a-palindrome-in-a-tree/v1-compare-all-pairs-of-masks && make test)
(cd 2791-count-paths-that-can-form-a-palindrome-in-a-tree/v2-letter-parity-from-the-root && make test)
```

**2812. Find the Safest Path in a Grid**

```bash
(cd 2812-find-the-safest-path-in-a-grid/v1-lower-the-limit-step-by-step && make test)
(cd 2812-find-the-safest-path-in-a-grid/v2-distance-map-and-widest-path && make test)
```

**2817. Minimum Absolute Difference Between Elements With Constraint**

```bash
(cd 2817-minimum-absolute-difference-between-elements-with-constraint/v1-all-pairs && make test)
(cd 2817-minimum-absolute-difference-between-elements-with-constraint/v2-sorted-array-that-lags-behind && make test)
```

**2833. Furthest Point From Origin**

```bash
(cd 2833-furthest-point-from-origin/v1-walk-twice && make test)
(cd 2833-furthest-point-from-origin/v2-blanks-strengthen-the-larger-side && make test)
```

**2843. Count Symmetric Integers**

```bash
(cd 2843-count-symmetric-integers/v1-test-every-number && make test)
(cd 2843-count-symmetric-integers/v2-count-up-to-a-limit && make test)
```

**2858. Minimum Edge Reversals So Every Node Is Reachable**

```bash
(cd 2858-minimum-edge-reversals-so-every-node-is-reachable/v1-one-search-per-node && make test)
(cd 2858-minimum-edge-reversals-so-every-node-is-reachable/v2-reroot-the-tree && make test)
```

**2861. Maximum Number of Alloys**

```bash
(cd 2861-maximum-number-of-alloys/v1-use-up-the-stock-then-divide && make test)
(cd 2861-maximum-number-of-alloys/v2-search-the-number-per-machine && make test)
```

**2866. Beautiful Towers II**

```bash
(cd 2866-beautiful-towers-ii/v1-try-every-peak && make test)
(cd 2866-beautiful-towers-ii/v2-best-slope-from-both-sides && make test)
```

**2874. Maximum Value of an Ordered Triplet II**

```bash
(cd 2874-maximum-value-of-an-ordered-triplet-ii/v1-maxima-on-both-sides && make test)
(cd 2874-maximum-value-of-an-ordered-triplet-ii/v2-three-running-maxima && make test)
```

**2904. Shortest and Lexicographically Smallest Beautiful String**

```bash
(cd 2904-shortest-and-lexicographically-smallest-beautiful-string/v1-all-substrings-by-length && make test)
(cd 2904-shortest-and-lexicographically-smallest-beautiful-string/v2-window-from-one-to-one && make test)
```

**2918. Minimum Equal Sum of Two Arrays After Replacing Zeros**

```bash
(cd 2918-minimum-equal-sum-of-two-arrays-after-replacing-zeros/v1-really-fill-in-the-numbers && make test)
(cd 2918-minimum-equal-sum-of-two-arrays-after-replacing-zeros/v2-compare-the-smallest-sums && make test)
```

**2929. Distribute Candies Among Children II**

```bash
(cd 2929-distribute-candies-among-children-ii/v1-loop-over-the-first-child && make test)
(cd 2929-distribute-candies-among-children-ii/v2-inclusion-and-exclusion && make test)
```

**2939. Maximum Xor Product**

```bash
(cd 2939-maximum-xor-product/v1-try-every-x && make test)
(cd 2939-maximum-xor-product/v2-decide-bit-by-bit && make test)
```

**2942. Find Words Containing Character**

```bash
(cd 2942-find-words-containing-character/v1-a-set-of-letters-per-word && make test)
(cd 2942-find-words-containing-character/v2-search-each-word && make test)
```

**2946. Matrix Similarity After Cyclic Shifts**

```bash
(cd 2946-matrix-similarity-after-cyclic-shifts/v1-simulate-all-steps && make test)
(cd 2946-matrix-similarity-after-cyclic-shifts/v2-compare-with-the-shifted-index && make test)
```

**2948. Make Lexicographically Smallest Array by Swapping Elements**

```bash
(cd 2948-make-lexicographically-smallest-array-by-swapping-elements/v1-repeated-allowed-swaps && make test)
(cd 2948-make-lexicographically-smallest-array-by-swapping-elements/v2-sort-and-cut-into-groups && make test)
```

**2954. Count the Number of Infection Sequences**

```bash
(cd 2954-count-the-number-of-infection-sequences/v1-binomials-with-pascal-s-triangle && make test)
(cd 2954-count-the-number-of-infection-sequences/v2-mix-the-gaps-double-the-inner-ones && make test)
```

**2956. Find Common Elements Between Two Arrays**

```bash
(cd 2956-find-common-elements-between-two-arrays/v1-search-in-the-other-array && make test)
(cd 2956-find-common-elements-between-two-arrays/v2-mark-the-values && make test)
```

**2958. Length of Longest Subarray With at Most K Frequency**

```bash
(cd 2958-length-of-longest-subarray-with-at-most-k-frequency/v1-extend-from-each-start && make test)
(cd 2958-length-of-longest-subarray-with-at-most-k-frequency/v2-shrink-until-the-count-fits && make test)
```

**2962. Count Subarrays Where Max Element Appears at Least K Times**

```bash
(cd 2962-count-subarrays-where-max-element-appears-at-least-k-times/v1-list-of-the-positions && make test)
(cd 2962-count-subarrays-where-max-element-appears-at-least-k-times/v2-count-the-valid-starts && make test)
```

**2965. Find Missing and Repeated Values**

```bash
(cd 2965-find-missing-and-repeated-values/v1-count-the-numbers && make test)
(cd 2965-find-missing-and-repeated-values/v2-sum-and-sum-of-squares && make test)
```

**2974. Minimum Number Game**

```bash
(cd 2974-minimum-number-game/v1-search-the-smallest-number-each-time && make test)
(cd 2974-minimum-number-game/v2-sort-and-swap-pairs && make test)
```

**3005. Count Elements With Maximum Frequency**

```bash
(cd 3005-count-elements-with-maximum-frequency/v1-count-first-then-add && make test)
(cd 3005-count-elements-with-maximum-frequency/v2-update-the-total-while-counting && make test)
```

**3010. Divide an Array Into Subarrays With Minimum Cost I**

```bash
(cd 3010-divide-an-array-into-subarrays-with-minimum-cost-i/v1-try-all-divisions && make test)
(cd 3010-divide-an-array-into-subarrays-with-minimum-cost-i/v2-two-smallest-after-the-first && make test)
```

**3019. Number of Changing Keys**

```bash
(cd 3019-number-of-changing-keys/v1-convert-to-lower-case && make test)
(cd 3019-number-of-changing-keys/v2-ignore-the-case-bit && make test)
```

**3020. Find the Maximum Number of Elements in Subset**

```bash
(cd 3020-find-the-maximum-number-of-elements-in-subset/v1-count-by-scanning && make test)
(cd 3020-find-the-maximum-number-of-elements-in-subset/v2-follow-the-squares && make test)
```

**3021. Alice and Bob Playing Flower Game**

```bash
(cd 3021-alice-and-bob-playing-flower-game/v1-test-all-pairs && make test)
(cd 3021-alice-and-bob-playing-flower-game/v2-odd-total && make test)
```

**3026. Maximum Good Subarray Sum**

```bash
(cd 3026-maximum-good-subarray-sum/v1-all-pairs-of-ends && make test)
(cd 3026-maximum-good-subarray-sum/v2-smallest-prefix-for-each-first-value && make test)
```

**3034. Number of Subarrays That Match a Pattern I**

```bash
(cd 3034-number-of-subarrays-that-match-a-pattern-i/v1-compare-at-every-start && make test)
(cd 3034-number-of-subarrays-that-match-a-pattern-i/v2-search-with-the-kmp-algorithm && make test)
```

**3035. Maximum Palindromes After Operations**

```bash
(cd 3035-maximum-palindromes-after-operations/v1-choose-words-with-a-knapsack && make test)
(cd 3035-maximum-palindromes-after-operations/v2-spend-pairs-on-short-words && make test)
```

**3043. Find the Length of the Longest Common Prefix**

```bash
(cd 3043-find-the-length-of-the-longest-common-prefix/v1-set-of-all-prefixes && make test)
(cd 3043-find-the-length-of-the-longest-common-prefix/v2-trie-of-digits && make test)
```

**3067. Count Pairs of Connectable Servers in a Weighted Tree Network**

```bash
(cd 3067-count-pairs-of-connectable-servers-in-a-weighted-tree-network/v1-distances-between-all-servers && make test)
(cd 3067-count-pairs-of-connectable-servers-in-a-weighted-tree-network/v2-branch-by-branch && make test)
```

**3069. Distribute Elements Into Two Arrays I**

```bash
(cd 3069-distribute-elements-into-two-arrays-i/v1-one-array-from-both-ends && make test)
(cd 3069-distribute-elements-into-two-arrays-i/v2-two-lists && make test)
```

**3071. Minimum Operations to Write the Letter Y on a Grid**

```bash
(cd 3071-minimum-operations-to-write-the-letter-y-on-a-grid/v1-try-all-six-patterns && make test)
(cd 3071-minimum-operations-to-write-the-letter-y-on-a-grid/v2-count-values-inside-and-outside && make test)
```

**3076. Shortest Uncommon Substring in an Array**

```bash
(cd 3076-shortest-uncommon-substring-in-an-array/v1-search-in-all-other-words && make test)
(cd 3076-shortest-uncommon-substring-in-an-array/v2-count-the-words-per-substring && make test)
```

**3090. Maximum Length Substring With Two Occurrences**

```bash
(cd 3090-maximum-length-substring-with-two-occurrences/v1-extend-from-every-start && make test)
(cd 3090-maximum-length-substring-with-two-occurrences/v2-shrink-when-a-letter-occurs-three-times && make test)
```

**3105. Longest Strictly Increasing or Strictly Decreasing Subarray**

```bash
(cd 3105-longest-strictly-increasing-or-strictly-decreasing-subarray/v1-extend-from-every-start && make test)
(cd 3105-longest-strictly-increasing-or-strictly-decreasing-subarray/v2-two-run-lengths && make test)
```

**3108. Minimum Cost Walk in Weighted Graph**

```bash
(cd 3108-minimum-cost-walk-in-weighted-graph/v1-search-each-component && make test)
(cd 3108-minimum-cost-walk-in-weighted-graph/v2-union-with-the-and-of-all-weights && make test)
```

**3136. Valid Word**

```bash
(cd 3136-valid-word/v1-sets-of-characters && make test)
(cd 3136-valid-word/v2-one-pass-with-flags && make test)
```

**3151. Special Array I**

```bash
(cd 3151-special-array-i/v1-compare-with-the-expected-pattern && make test)
(cd 3151-special-array-i/v2-compare-neighbouring-parities && make test)
```

**3161. Block Placement Queries**

```bash
(cd 3161-block-placement-queries/v1-walk-over-the-obstacles && make test)
(cd 3161-block-placement-queries/v2-sorted-obstacles-with-a-tree-of-gaps && make test)
```

**3170. Lexicographically Minimum String After Removing Stars**

```bash
(cd 3170-lexicographically-minimum-string-after-removing-stars/v1-search-to-the-left && make test)
(cd 3170-lexicographically-minimum-string-after-removing-stars/v2-one-stack-per-letter && make test)
```

**3174. Clear Digits**

```bash
(cd 3174-clear-digits/v1-delete-step-by-step && make test)
(cd 3174-clear-digits/v2-digits-pop-letters && make test)
```

**3186. Maximum Total Damage With Spell Casting**

```bash
(cd 3186-maximum-total-damage-with-spell-casting/v1-different-values-with-a-binary-search && make test)
(cd 3186-maximum-total-damage-with-spell-casting/v2-sorted-values-with-a-second-pointer && make test)
```

**3191. Minimum Operations to Make Binary Array Elements Equal to One I**

```bash
(cd 3191-minimum-operations-to-make-binary-array-elements-equal-to-one-i/v1-flip-in-a-copy && make test)
(cd 3191-minimum-operations-to-make-binary-array-elements-equal-to-one-i/v2-carry-the-active-flips && make test)
```

**3195. Find the Minimum Area to Cover All Ones I**

```bash
(cd 3195-find-the-minimum-area-to-cover-all-ones-i/v1-remove-empty-border-lines && make test)
(cd 3195-find-the-minimum-area-to-cover-all-ones-i/v2-bounding-box && make test)
```

**3202. Find the Maximum Length of Valid Subsequence II**

```bash
(cd 3202-find-the-maximum-length-of-valid-subsequence-ii/v1-table-of-the-last-two-remainders && make test)
(cd 3202-find-the-maximum-length-of-valid-subsequence-ii/v2-fix-the-common-remainder && make test)
```

**3203. Find Minimum Diameter After Merging Two Trees**

```bash
(cd 3203-find-minimum-diameter-after-merging-two-trees/v1-search-from-every-node && make test)
(cd 3203-find-minimum-diameter-after-merging-two-trees/v2-two-searches-per-tree && make test)
```

**3208. Alternating Groups II**

```bash
(cd 3208-alternating-groups-ii/v1-check-every-group && make test)
(cd 3208-alternating-groups-ii/v2-length-of-the-alternating-run && make test)
```

**3217. Delete Nodes From Linked List Present in Array**

```bash
(cd 3217-delete-nodes-from-linked-list-present-in-array/v1-search-in-the-array && make test)
(cd 3217-delete-nodes-from-linked-list-present-in-array/v2-set-and-dummy-node && make test)
```

**3234. Count the Number of Substrings With Dominant Ones**

```bash
(cd 3234-count-the-number-of-substrings-with-dominant-ones/v1-count-every-substring && make test)
(cd 3234-count-the-number-of-substrings-with-dominant-ones/v2-jump-from-zero-to-zero && make test)
```

**3304. Find the K-th Character in String Game I**

```bash
(cd 3304-find-the-k-th-character-in-string-game-i/v1-build-the-string && make test)
(cd 3304-find-the-k-th-character-in-string-game-i/v2-count-the-ones && make test)
```

**3314. Construct the Minimum Bitwise Array I**

```bash
(cd 3314-construct-the-minimum-bitwise-array-i/v1-try-all-smaller-numbers && make test)
(cd 3314-construct-the-minimum-bitwise-array-i/v2-clear-one-bit && make test)
```

**3315. Construct the Minimum Bitwise Array II**

```bash
(cd 3315-construct-the-minimum-bitwise-array-ii/v1-try-to-remove-each-bit && make test)
(cd 3315-construct-the-minimum-bitwise-array-ii/v2-remove-one-of-the-last-ones && make test)
```

**3318. Find X-Sum of All K-Long Subarrays I**

```bash
(cd 3318-find-x-sum-of-all-k-long-subarrays-i/v1-count-every-window && make test)
(cd 3318-find-x-sum-of-all-k-long-subarrays-i/v2-two-sorted-arrays && make test)
```

**3330. Find the Original Typed String I**

```bash
(cd 3330-find-the-original-typed-string-i/v1-generate-all-texts && make test)
(cd 3330-find-the-original-typed-string-i/v2-count-equal-neighbours && make test)
```

**3336. Find the Number of Subsequences With Equal GCD**

```bash
(cd 3336-find-the-number-of-subsequences-with-equal-gcd/v1-try-all-assignments && make test)
(cd 3336-find-the-number-of-subsequences-with-equal-gcd/v2-dp-over-both-divisors && make test)
```

**3345. Smallest Divisible Digit Product I**

```bash
(cd 3345-smallest-divisible-digit-product-i/v1-count-up && make test)
(cd 3345-smallest-divisible-digit-product-i/v2-choose-the-last-digit && make test)
```

**3356. Zero Array Transformation II**

```bash
(cd 3356-zero-array-transformation-ii/v1-binary-search-over-k && make test)
(cd 3356-zero-array-transformation-ii/v2-use-queries-only-on-demand && make test)
```

**3399. Smallest Substring With Identical Characters II**

```bash
(cd 3399-smallest-substring-with-identical-characters-ii/v1-split-the-longest-group && make test)
(cd 3399-smallest-substring-with-identical-characters-ii/v2-search-the-allowed-length && make test)
```

**3408. Design Task Manager**

```bash
(cd 3408-design-task-manager/v1-sorted-array && make test)
(cd 3408-design-task-manager/v2-heap-with-outdated-entries && make test)
```

**3414. Maximum Score of Non-overlapping Intervals**

```bash
(cd 3414-maximum-score-of-non-overlapping-intervals/v1-try-all-choices && make test)
(cd 3414-maximum-score-of-non-overlapping-intervals/v2-best-choice-for-each-number-of-intervals && make test)
```

**3418. Maximum Amount of Money Robot Can Earn**

```bash
(cd 3418-maximum-amount-of-money-robot-can-earn/v1-recursion-with-memory && make test)
(cd 3418-maximum-amount-of-money-robot-can-earn/v2-three-values-per-cell && make test)
```

**3432. Count Partitions with Even Sum Difference**

```bash
(cd 3432-count-partitions-with-even-sum-difference/v1-add-up-both-sides && make test)
(cd 3432-count-partitions-with-even-sum-difference/v2-parity-of-the-total && make test)
```

**3445. Maximum Difference Between Even and Odd Frequency II**

```bash
(cd 3445-maximum-difference-between-even-and-odd-frequency-ii/v1-count-every-substring && make test)
(cd 3445-maximum-difference-between-even-and-odd-frequency-ii/v2-best-prefix-per-parity && make test)
```

**3459. Length of Longest V-Shaped Diagonal Segment**

```bash
(cd 3459-length-of-longest-v-shaped-diagonal-segment/v1-try-every-turning-point && make test)
(cd 3459-length-of-longest-v-shaped-diagonal-segment/v2-memoize-position-direction-and-turn && make test)
```

**3471. Find the Largest Almost Missing Integer**

```bash
(cd 3471-find-the-largest-almost-missing-integer/v1-look-at-every-window && make test)
(cd 3471-find-the-largest-almost-missing-integer/v2-only-the-ends-matter && make test)
```

**3474. Lexicographically Smallest Generated String**

```bash
(cd 3474-lexicographically-smallest-generated-string/v1-letter-by-letter-with-going-back && make test)
(cd 3474-lexicographically-smallest-generated-string/v2-fill-then-repair && make test)
```

**3477. Fruits Into Baskets II**

```bash
(cd 3477-fruits-into-baskets-ii/v1-look-at-each-basket && make test)
(cd 3477-fruits-into-baskets-ii/v2-leftmost-basket-that-is-large-enough && make test)
```

**3480. Maximize Subarrays After Removing One Conflicting Pair**

```bash
(cd 3480-maximize-subarrays-after-removing-one-conflicting-pair/v1-remove-each-pair-and-count && make test)
(cd 3480-maximize-subarrays-after-removing-one-conflicting-pair/v2-the-two-strongest-limits && make test)
```

**3483. Unique 3-Digit Even Numbers**

```bash
(cd 3483-unique-3-digit-even-numbers/v1-choose-three-places && make test)
(cd 3483-unique-3-digit-even-numbers/v2-test-all-even-numbers && make test)
```

**3484. Design Spreadsheet**

```bash
(cd 3484-design-spreadsheet/v1-two-dimensional-array && make test)
(cd 3484-design-spreadsheet/v2-map-of-set-cells && make test)
```

**3487. Maximum Unique Subarray Sum After Deletion**

```bash
(cd 3487-maximum-unique-subarray-sum-after-deletion/v1-sort-and-go-down && make test)
(cd 3487-maximum-unique-subarray-sum-after-deletion/v2-sum-of-different-positive-numbers && make test)
```

**3488. Closest Equal Element Queries**

```bash
(cd 3488-closest-equal-element-queries/v1-search-outwards && make test)
(cd 3488-closest-equal-element-queries/v2-two-rounds-in-each-direction && make test)
```

**3494. Find the Minimum Amount of Time to Brew Potions**

```bash
(cd 3494-find-the-minimum-amount-of-time-to-brew-potions/v1-finish-time-of-every-wizard && make test)
(cd 3494-find-the-minimum-amount-of-time-to-brew-potions/v2-shortest-distance-between-starts && make test)
```

**3499. Maximize Active Section with Trade I**

```bash
(cd 3499-maximize-active-section-with-trade-i/v1-list-of-all-blocks && make test)
(cd 3499-maximize-active-section-with-trade-i/v2-two-neighbouring-gaps && make test)
```

**3507. Minimum Pair Removal to Sort Array I**

```bash
(cd 3507-minimum-pair-removal-to-sort-array-i/v1-search-and-shift && make test)
(cd 3507-minimum-pair-removal-to-sort-array-i/v2-heap-and-linked-neighbours && make test)
```

**3532. Path Existence Queries in a Graph I**

```bash
(cd 3532-path-existence-queries-in-a-graph-i/v1-union-find && make test)
(cd 3532-path-existence-queries-in-a-graph-i/v2-number-the-groups && make test)
```

**3607. Power Grid Maintenance**

```bash
(cd 3607-power-grid-maintenance/v1-search-the-grid-for-each-check && make test)
(cd 3607-power-grid-maintenance/v2-grid-lists-with-moving-pointers && make test)
```
