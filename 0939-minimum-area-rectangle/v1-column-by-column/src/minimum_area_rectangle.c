#include "minimum_area_rectangle.h"

#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "hash_map.h"
#include "util.h"

static int by_x_and_y(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(p, q) : cmp_int(p + 1, q + 1);
}

int min_area_rect(int (*points)[2], int n) {
    int (*p)[2] = xmalloc((size_t)n * sizeof *p), best = INT_MAX;
    memcpy(p, points, (size_t)n * sizeof *p);
    qsort(p, (size_t)n, sizeof *p, by_x_and_y);
    HashMap last = {0}; /* pair of y values -> last x with points at both */
    for (int j = 0; j < n; j++) {
        for (int i = j - 1; i >= 0 && p[i][0] == p[j][0]; i--) {
            long long pair = p[i][1] * 100000LL + p[j][1], *before = map_find(&last, pair);
            if (before) best = imin(best, (p[j][0] - (int)*before) * (p[j][1] - p[i][1]));
            map_put(&last, pair, p[j][0]);
        }
    }
    map_free(&last);
    free(p);
    return best == INT_MAX ? 0 : best;
}
