#include "count_shortest_paths.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"

int count_paths(int n, int (*roads)[3], int m) {
    const long long far = LLONG_MAX / 4;
    long long (*time)[n] = xmalloc((size_t)n * sizeof *time), (*ways)[n] = xcalloc((size_t)n, sizeof *ways);
    for (int i = 0; i < n * n; i++) {
        time[i / n][i % n] = i / n == i % n ? 0 : far;
        ways[i / n][i % n] = i / n == i % n;
    }
    for (int i = 0; i < m; i++) {
        int a = roads[i][0], b = roads[i][1];
        time[a][b] = time[b][a] = roads[i][2];
        ways[a][b] = ways[b][a] = 1;
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                long long t = time[i][k] + time[k][j], w = ways[i][k] * ways[k][j] % 1000000007;
                if (i == k || j == k || t >= far || t > time[i][j]) continue;
                ways[i][j] = t < time[i][j] ? w : (ways[i][j] + w) % 1000000007;
                time[i][j] = t;
            }
        }
    }
    int result = (int)ways[0][n - 1];
    free(time);
    free(ways);
    return result;
}
