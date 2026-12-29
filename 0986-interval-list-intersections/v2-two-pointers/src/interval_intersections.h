#ifndef INTERVAL_INTERSECTIONS_H
#define INTERVAL_INTERSECTIONS_H

#include "vec.h"

/*
 * Both lists of closed intervals are sorted and disjoint. Returns the intervals that both have in common. The caller frees
 * them.
 */
Vec2 interval_intersection(int (*first_list)[2], int m, int (*second_list)[2], int n);

#endif
