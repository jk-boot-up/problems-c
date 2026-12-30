#include "maximum_path_quality.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

typedef struct {
    int *values, (*edges)[3];
    Vec *at; /* indices of the edges at each node */
    int best;
} Walk;

static void go(Walk *w, int u, int left, int quality) {
    int value = w->values[u];
    w->values[u] = 0; /* the value counts only once */
    quality += value;
    if (u == 0) w->best = imax(w->best, quality);
    for (int i = 0; i < w->at[u].len; i++) {
        const int *e = w->edges[w->at[u].data[i]];
        if (e[2] <= left) go(w, e[0] == u ? e[1] : e[0], left - e[2], quality);
    }
    w->values[u] = value;
}

int maximal_path_quality(const int *values, int n, int (*edges)[3], int m, int max_time) {
    Walk w = {copy_ints(values, n), edges, xcalloc((size_t)n, sizeof(Vec)), 0};
    for (int i = 0; i < m; i++) {
        vec_push(&w.at[edges[i][0]], i);
        vec_push(&w.at[edges[i][1]], i);
    }
    go(&w, 0, max_time, 0);
    for (int i = 0; i < n; i++) vec_free(&w.at[i]);
    free(w.at);
    free(w.values);
    return w.best;
}
