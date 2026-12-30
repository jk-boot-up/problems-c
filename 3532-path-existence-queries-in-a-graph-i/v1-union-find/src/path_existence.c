#include "path_existence.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

void path_existence_queries(int n, const int *nums, int max_diff, int (*queries)[2], int q, bool *out) {
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 1; i < n; i++) {
        if (nums[i] - nums[i - 1] <= max_diff) parent[find(parent, i)] = find(parent, i - 1);
    }
    for (int i = 0; i < q; i++) out[i] = find(parent, queries[i][0]) == find(parent, queries[i][1]);
    free(parent);
}
