#ifndef ZERO_ARRAY_TWO_H
#define ZERO_ARRAY_TWO_H

/*
 * Each of the q queries {l, r, value} allows to lower every number with an index from l to r by at most the value. Returns
 * the smallest k for which the first k queries are enough to make all n numbers 0, or -1.
 */
int min_zero_array(const int *nums, int n, int (*queries)[3], int q);

#endif
