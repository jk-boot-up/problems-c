#include "maximum_groups.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int magnificent_sets(int n, int (*edges)[2], int m) {
    const int far = 1000000;
    int (*d)[n] = xmalloc((size_t)n * sizeof *d), total = 0;
    for (int i = 0; i < n * n; i++) d[i / n][i % n] = i / n == i % n ? 0 : far;
    for (int e = 0; e < m; e++) d[edges[e][0] - 1][edges[e][1] - 1] = d[edges[e][1] - 1][edges[e][0] - 1] = 1;
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) d[i][j] = imin(d[i][j], d[i][k] + d[k][j]);
        }
    }
    bool *done = xcalloc((size_t)n, sizeof *done), possible = true;
    for (int i = 0; i < n && possible; i++) {
        for (int e = 0; e < m; e++) {
            int a = d[i][edges[e][0] - 1];
            if (a < far && a == d[i][edges[e][1] - 1]) possible = false;
        }
        if (done[i]) continue;
        int longest = 0; /* within the component of node i */
        for (int a = 0; a < n; a++) {
            if (d[i][a] == far) continue;
            done[a] = true;
            for (int b = 0; b < n; b++) {
                if (d[a][b] < far) longest = imax(longest, d[a][b]);
            }
        }
        total += longest + 1;
    }
    free(d);
    free(done);
    return possible ? total : -1;
}
