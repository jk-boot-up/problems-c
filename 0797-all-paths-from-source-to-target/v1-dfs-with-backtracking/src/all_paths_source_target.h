#ifndef ALL_PATHS_SOURCE_TARGET_H
#define ALL_PATHS_SOURCE_TARGET_H

#include "vec.h"

/* graph[i] lists the nodes that follow node i; there are no cycles. Returns all paths from node 0 to node n - 1. */
Vec2 all_paths_source_target(const Vec *graph, int n);

#endif
