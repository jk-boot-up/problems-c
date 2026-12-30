#include "eventual_safe_states.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

enum { NEW, OPEN, SAFE }; /* OPEN: on the current path, or known to be unsafe */

static bool is_safe(const Vec *graph, int u, char *color) {
    if (color[u] != NEW) return color[u] == SAFE;
    color[u] = OPEN;
    for (int k = 0; k < graph[u].len; k++) {
        if (!is_safe(graph, graph[u].data[k], color)) return false;
    }
    color[u] = SAFE;
    return true;
}

Vec eventual_safe_nodes(const Vec *graph, int n) {
    char *color = xcalloc((size_t)n, 1);
    Vec out = {0};
    for (int i = 0; i < n; i++) {
        if (is_safe(graph, i, color)) vec_push(&out, i);
    }
    free(color);
    return out;
}
