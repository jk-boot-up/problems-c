#ifndef PERMUTATIONS_H
#define PERMUTATIONS_H

#include "vec.h"

/* Returns every order of the n distinct values. The caller frees them. */
Vec2 permute(const int *nums, int n);

#endif
