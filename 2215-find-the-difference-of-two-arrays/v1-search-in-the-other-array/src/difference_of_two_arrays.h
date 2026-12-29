#ifndef DIFFERENCE_OF_TWO_ARRAYS_H
#define DIFFERENCE_OF_TWO_ARRAYS_H

#include "vec.h"

/* Returns two rows: the values found only in nums1 and those found only in nums2, each once. The caller frees them. */
Vec2 find_difference(const int *nums1, int n1, const int *nums2, int n2);

#endif
