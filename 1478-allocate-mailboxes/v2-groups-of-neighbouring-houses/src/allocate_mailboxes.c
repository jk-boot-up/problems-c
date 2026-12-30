#include "allocate_mailboxes.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int min_distance(const int *houses, int n, int k) {
    int *h = copy_ints(houses, n), (*cost)[n] = xcalloc((size_t)n, sizeof *cost);
    sort_ints(h, n);
    for (int i = n - 2; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) cost[i][j] = h[j] - h[i] + (i + 1 < j ? cost[i + 1][j - 1] : 0);
    }
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    for (int j = 1; j <= n; j++) best[j] = cost[0][j - 1];
    for (int boxes = 2; boxes <= k; boxes++) {
        for (int j = n; j > 0; j--) {
            for (int i = 0; i < j; i++) best[j] = imin(best[j], best[i] + cost[i][j - 1]);
        }
    }
    int result = best[n];
    free(h);
    free(cost);
    free(best);
    return result;
}
