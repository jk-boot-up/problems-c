#ifndef MERGE_INTERVALS_H
#define MERGE_INTERVALS_H

#include "vec.h"

/* Merges the intervals that overlap or touch; the result is sorted. The caller frees it. */
Vec2 merge(int (*intervals)[2], int n);

#endif
