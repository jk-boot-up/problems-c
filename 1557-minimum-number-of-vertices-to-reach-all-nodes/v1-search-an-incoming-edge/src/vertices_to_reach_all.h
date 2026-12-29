#ifndef VERTICES_TO_REACH_ALL_H
#define VERTICES_TO_REACH_ALL_H

#include "vec.h"

/*
 * The m edges {from, to} have no cycle. Returns the smallest set of vertices from which all n vertices can be reached,
 * sorted. The caller frees it.
 */
Vec find_smallest_set_of_vertices(int n, int (*edges)[2], int m);

#endif
