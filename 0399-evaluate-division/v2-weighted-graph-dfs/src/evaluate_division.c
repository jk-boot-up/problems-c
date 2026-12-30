#include "evaluate_division.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

/* An edge a -> b with a / b = ratio; the edges that leave one variable form a linked list. */
typedef struct {
    int to;
    double ratio;
    int next; /* index of the next edge, or -1 */
} Edge;

static int add(StrMap *ids, int *first, const char *name) {
    int id = (int)smap_get(ids, name, -1);
    if (id < 0) {
        id = ids->map.size;
        smap_put(ids, name, id);
        first[id] = -1;
    }
    return id;
}

static double dfs(const Edge *edges, const int *first, int cur, int target, bool *seen) {
    if (cur == target) return 1.0;
    seen[cur] = true;
    for (int e = first[cur]; e >= 0; e = edges[e].next) {
        if (seen[edges[e].to]) continue;
        double rest = dfs(edges, first, edges[e].to, target, seen);
        if (rest >= 0) return edges[e].ratio * rest;
    }
    return -1.0;
}

double *calc_equation(char *const (*equations)[2], const double *values, int n, char *const (*queries)[2], int q) {
    StrMap ids = {0};
    int *first = xmalloc((size_t)(2 * n) * sizeof *first);
    Edge *edges = xmalloc((size_t)(2 * n) * sizeof *edges);
    for (int i = 0; i < n; i++) {
        int a = add(&ids, first, equations[i][0]), b = add(&ids, first, equations[i][1]);
        edges[2 * i] = (Edge){b, values[i], first[a]};
        first[a] = 2 * i;
        edges[2 * i + 1] = (Edge){a, 1.0 / values[i], first[b]};
        first[b] = 2 * i + 1;
    }
    double *out = xmalloc((size_t)q * sizeof *out);
    for (int i = 0; i < q; i++) {
        int c = (int)smap_get(&ids, queries[i][0], -1), d = (int)smap_get(&ids, queries[i][1], -1);
        bool *seen = xcalloc((size_t)(2 * n), sizeof *seen);
        out[i] = c < 0 || d < 0 ? -1.0 : dfs(edges, first, c, d, seen);
        free(seen);
    }
    smap_free(&ids);
    free(first);
    free(edges);
    return out;
}
