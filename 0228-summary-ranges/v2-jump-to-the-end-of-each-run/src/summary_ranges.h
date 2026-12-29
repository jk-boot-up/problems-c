#ifndef SUMMARY_RANGES_H
#define SUMMARY_RANGES_H

#include "vec.h"

/* Returns the ranges of consecutive values in the sorted nums, as "a->b" or "a". The caller frees them. */
StrVec summary_ranges(const int *nums, int n);

#endif
