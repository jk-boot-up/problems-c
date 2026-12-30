#include "city_with_fewest_neighbors.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int find_the_city(int n, int (*edges)[3], int m, int distance_threshold) {
    int (*d)[n] = xmalloc((size_t)n * sizeof *d), best = -1, fewest = n;
    for (int i = 0; i < n * n; i++) d[i / n][i % n] = i / n == i % n ? 0 : 1000000000;
    for (int i = 0; i < m; i++) d[edges[i][0]][edges[i][1]] = d[edges[i][1]][edges[i][0]] = edges[i][2];
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) d[i][j] = imin(d[i][j], d[i][k] + d[k][j]);
        }
    }
    for (int i = 0; i < n; i++) {
        int near = 0;
        for (int j = 0; j < n; j++) near += i != j && d[i][j] <= distance_threshold;
        if (near > fewest) continue;
        fewest = near;
        best = i;
    }
    free(d);
    return best;
}
