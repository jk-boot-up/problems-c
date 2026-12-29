#ifndef K_CLOSEST_POINTS_H
#define K_CLOSEST_POINTS_H

#include "vec.h"

/* Returns the k points nearest to (0, 0), in any order. The points may be put in another order. The caller frees the result. */
Vec2 k_closest(int (*points)[2], int n, int k);

#endif
