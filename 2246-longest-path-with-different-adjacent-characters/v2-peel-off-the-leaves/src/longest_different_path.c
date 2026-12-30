#include "longest_different_path.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int longest_path(const int *parent, int n, const char *s) {
    int *open = xcalloc((size_t)n, sizeof *open), *chain = xmalloc((size_t)n * sizeof *chain), best = 1;
    for (int i = 1; i < n; i++) open[parent[i]]++;
    for (int i = 0; i < n; i++) chain[i] = 1;
    for (int leaf = 0; leaf < n; leaf++) {
        if (open[leaf] != 0) continue;
        for (int u = leaf; u > 0; u = parent[u]) {
            int p = parent[u];
            open[u] = -1; /* done */
            if (s[u] != s[p]) {
                best = imax(best, chain[p] + chain[u]);
                chain[p] = imax(chain[p], chain[u] + 1);
            }
            if (--open[p] > 0) break;
        }
    }
    free(open);
    free(chain);
    return best;
}
