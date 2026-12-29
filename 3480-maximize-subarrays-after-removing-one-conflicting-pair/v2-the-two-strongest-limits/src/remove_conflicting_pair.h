#ifndef REMOVE_CONFLICTING_PAIR_H
#define REMOVE_CONFLICTING_PAIR_H

/*
 * A contiguous part of 1, 2, ..., n is allowed if it does not contain both numbers of any of the p conflicting pairs.
 * Returns the largest number of allowed parts after exactly one pair is removed.
 */
long long max_subarrays(int n, int (*conflicting_pairs)[2], int p);

#endif
