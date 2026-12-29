#ifndef SUBSETS_H
#define SUBSETS_H

#include "vec.h"

/* Returns every subset of the n distinct values. The caller frees them. */
Vec2 subsets(const int *nums, int n);

#endif
