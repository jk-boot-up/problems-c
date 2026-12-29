#ifndef MATCH_PATTERN_H
#define MATCH_PATTERN_H

/*
 * The pattern consists of 1 (the next number is larger), 0 (equal) and -1 (smaller). Returns how many contiguous parts of
 * m + 1 numbers match it.
 */
int count_matching_subarrays(const int *nums, int n, const int *pattern, int m);

#endif
