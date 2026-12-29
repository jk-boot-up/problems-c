#ifndef COMBINATION_SUM_H
#define COMBINATION_SUM_H

#include "vec.h"

/* Returns every combination of the distinct candidates, each usable many times, that adds up to target. The caller frees them. */
Vec2 combination_sum(const int *candidates, int n, int target);

#endif
