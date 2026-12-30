#include "is_graph_bipartite.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

bool is_bipartite(const Vec *graph, int n) {
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    bool ok = true;
    for (int node = 0; node < n && ok; node++) {
        const Vec *next = &graph[node];
        for (int i = 0; i < next->len && ok; i++) {
            ok = find(parent, node) != find(parent, next->data[i]);
            parent[find(parent, next->data[i])] = find(parent, next->data[0]);
        }
    }
    free(parent);
    return ok;
}
