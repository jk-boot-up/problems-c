#include "maximum_path_quality.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"
#include "vec.h"

typedef struct {
    const int *values;
    int (*edges)[3];
    Vec *at;            /* indices of the edges at each node */
    int *home, *visits; /* shortest time to node 0; how often each node is on the walk */
    int best;
} Walk;

static void go(Walk *w, int u, int left, int quality) {
    if (w->visits[u]++ == 0) quality += w->values[u];
    w->best = imax(w->best, quality); /* the way home always fits */
    for (int i = 0; i < w->at[u].len; i++) {
        const int *e = w->edges[w->at[u].data[i]];
        int to = e[0] == u ? e[1] : e[0];
        if (left - e[2] >= w->home[to]) go(w, to, left - e[2], quality);
    }
    w->visits[u]--;
}

int maximal_path_quality(const int *values, int n, int (*edges)[3], int m, int max_time) {
    Walk w = {values, edges, xcalloc((size_t)n, sizeof(Vec)), xmalloc((size_t)n * sizeof(int)), xcalloc((size_t)n, sizeof(int)), 0};
    for (int i = 0; i < m; i++) {
        vec_push(&w.at[edges[i][0]], i);
        vec_push(&w.at[edges[i][1]], i);
    }
    for (int i = 0; i < n; i++) w.home[i] = INT_MAX;
    Heap queue = {0}; /* time and node */
    heap_push(&queue, 0, 0, 0);
    while (queue.len > 0) {
        HeapItem top = heap_pop(&queue);
        int u = (int)top.value;
        if (w.home[u] <= top.key) continue;
        w.home[u] = (int)top.key;
        for (int i = 0; i < w.at[u].len; i++) {
            const int *e = edges[w.at[u].data[i]];
            heap_push(&queue, top.key + e[2], 0, e[0] == u ? e[1] : e[0]);
        }
    }
    go(&w, 0, max_time, 0);
    for (int i = 0; i < n; i++) vec_free(&w.at[i]);
    free(w.at);
    free(w.home);
    free(w.visits);
    heap_free(&queue);
    return w.best;
}
