#include "vertices_to_reach_all.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec find_smallest_set_of_vertices(int n, int (*edges)[2], int m) {
    bool *reached = xcalloc((size_t)n, sizeof *reached);
    for (int i = 0; i < m; i++) reached[edges[i][1]] = true;
    Vec out = {0};
    for (int v = 0; v < n; v++) {
        if (!reached[v]) vec_push(&out, v);
    }
    free(reached);
    return out;
}
