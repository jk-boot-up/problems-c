#ifndef COLLECT_APPLES_H
#define COLLECT_APPLES_H

#include <stdbool.h>

/*
 * The n - 1 edges form a tree; each edge takes one second. Returns the shortest time to start at node 0, visit all nodes
 * with an apple and come back.
 */
int min_time(int n, int (*edges)[2], const bool *has_apple);

#endif
