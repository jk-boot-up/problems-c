#ifndef EVENTUAL_SAFE_STATES_H
#define EVENTUAL_SAFE_STATES_H

#include "vec.h"

/* graph[i] lists where the edges of node i lead. Returns the nodes from which every path ends, in ascending order. */
Vec eventual_safe_nodes(const Vec *graph, int n);

#endif
