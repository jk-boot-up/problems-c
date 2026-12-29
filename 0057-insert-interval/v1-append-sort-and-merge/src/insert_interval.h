#ifndef INSERT_INTERVAL_H
#define INSERT_INTERVAL_H

#include "vec.h"

/* Adds [start, end] to the sorted, disjoint intervals and merges where needed. The caller frees the result. */
Vec2 insert(int (*intervals)[2], int n, int start, int end);

#endif
