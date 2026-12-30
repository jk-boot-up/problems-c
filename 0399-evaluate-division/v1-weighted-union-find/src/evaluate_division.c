#include "evaluate_division.h"

#include <stdlib.h>

#include "alloc.h"
#include "hash_map.h"

/* Variables are numbered; parent and weight describe the union-find forest, with weight[x] = x / parent[x]. */
typedef struct {
    StrMap ids;
    int *parent;
    double *weight;
} Forest;

static int add(Forest *f, const char *name) {
    int id = (int)smap_get(&f->ids, name, -1);
    if (id < 0) {
        id = f->ids.map.size;
        smap_put(&f->ids, name, id);
        f->parent[id] = id;
        f->weight[id] = 1.0;
    }
    return id;
}

static int find(Forest *f, int x) {
    int p = f->parent[x];
    if (p != x) {
        int root = find(f, p);
        f->weight[x] *= f->weight[p];
        f->parent[x] = root;
    }
    return f->parent[x];
}

double *calc_equation(char *const (*equations)[2], const double *values, int n, char *const (*queries)[2], int q) {
    Forest f = {{{0}}, xmalloc((size_t)(2 * n) * sizeof(int)), xmalloc((size_t)(2 * n) * sizeof(double))};
    for (int i = 0; i < n; i++) {
        int a = add(&f, equations[i][0]), b = add(&f, equations[i][1]), ra = find(&f, a), rb = find(&f, b);
        if (ra != rb) {
            f.parent[ra] = rb;
            f.weight[ra] = values[i] * f.weight[b] / f.weight[a];
        }
    }
    double *out = xmalloc((size_t)q * sizeof *out);
    for (int i = 0; i < q; i++) {
        int c = (int)smap_get(&f.ids, queries[i][0], -1), d = (int)smap_get(&f.ids, queries[i][1], -1);
        out[i] = c < 0 || d < 0 || find(&f, c) != find(&f, d) ? -1.0 : f.weight[c] / f.weight[d];
    }
    smap_free(&f.ids);
    free(f.parent);
    free(f.weight);
    return out;
}
