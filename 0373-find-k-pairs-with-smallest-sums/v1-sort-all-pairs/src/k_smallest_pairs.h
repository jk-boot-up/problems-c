#ifndef K_SMALLEST_PAIRS_H
#define K_SMALLEST_PAIRS_H

#include "vec.h"

/* Returns the k pairs (one value of each sorted array) with the smallest sums. The caller frees them. */
Vec2 k_smallest_pairs(const int *nums1, int n1, const int *nums2, int n2, int k);

#endif
