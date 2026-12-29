#ifndef SUM_DIVISIBLE_BY_P_H
#define SUM_DIVISIBLE_BY_P_H

/*
 * Returns the length of the shortest contiguous part (it can be empty, but not the whole array) after whose removal the sum
 * is divisible by p, or -1.
 */
int min_subarray(const int *nums, int n, int p);

#endif
