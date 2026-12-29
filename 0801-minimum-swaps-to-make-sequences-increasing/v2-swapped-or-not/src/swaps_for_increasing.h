#ifndef SWAPS_FOR_INCREASING_H
#define SWAPS_FOR_INCREASING_H

/*
 * The numbers with the same index may be swapped between both arrays of length n. Returns the fewest swaps after which both
 * rise strictly; this is always possible. All numbers are >= 0.
 */
int min_swap(const int *nums1, const int *nums2, int n);

#endif
