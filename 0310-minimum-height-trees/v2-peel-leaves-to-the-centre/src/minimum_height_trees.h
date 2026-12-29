#ifndef MINIMUM_HEIGHT_TREES_H
#define MINIMUM_HEIGHT_TREES_H

#include "vec.h"

/* The n - 1 edges form a tree with the nodes 0 to n - 1. Returns all nodes that give the lowest tree when used as root. */
Vec find_min_height_trees(int n, int (*edges)[2]);

#endif
