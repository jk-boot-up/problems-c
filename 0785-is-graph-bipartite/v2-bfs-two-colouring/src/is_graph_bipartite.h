#ifndef IS_GRAPH_BIPARTITE_H
#define IS_GRAPH_BIPARTITE_H

#include <stdbool.h>

#include "vec.h"

/* graph[i] lists the neighbours of node i. Returns whether the n nodes can form two sides without a road inside a side. */
bool is_bipartite(const Vec *graph, int n);

#endif
