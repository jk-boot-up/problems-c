#include "min_cost_connect_points.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int cost;
    int a, b; /* indices of the two points */
} Pair;

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

int min_cost_connect_points(int (*points)[2], int n) {
    int count = 0, total = 0;
    Pair *pairs = xmalloc((size_t)n * (size_t)n / 2 * sizeof *pairs);
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            pairs[count++] = (Pair){abs(points[i][0] - points[j][0]) + abs(points[i][1] - points[j][1]), i, j};
        }
    }
    qsort(pairs, (size_t)count, sizeof *pairs, cmp_first);
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < count; i++) {
        int a = find(parent, pairs[i].a), b = find(parent, pairs[i].b);
        if (a == b) continue; /* they are joined already */
        parent[a] = b;
        total += pairs[i].cost;
    }
    free(pairs);
    free(parent);
    return total;
}
