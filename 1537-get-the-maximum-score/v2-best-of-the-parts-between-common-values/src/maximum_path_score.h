#ifndef MAXIMUM_PATH_SCORE_H
#define MAXIMUM_PATH_SCORE_H

/*
 * A path starts at the first number of one of the two ascending arrays and goes to its end; at a common value it may change
 * to the other array. Returns the largest sum of the numbers on a path, modulo 1,000,000,007.
 */
int max_sum(const int *nums1, int m, const int *nums2, int n);

#endif
