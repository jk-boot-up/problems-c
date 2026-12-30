#include "minimum_arrows.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int by_end(const void *a, const void *b) {
    return cmp_int((const int *)a + 1, (const int *)b + 1);
}

int find_min_arrow_shots(int (*points)[2], int n) {
    int (*p)[2] = xmalloc((size_t)n * sizeof *p);
    memcpy(p, points, (size_t)n * sizeof *p);
    qsort(p, (size_t)n, sizeof *p, by_end);
    int arrows = 1, x = p[0][1];
    for (int i = 1; i < n; i++) {
        if (p[i][0] > x) {
            arrows++;
            x = p[i][1];
        }
    }
    free(p);
    return arrows;
}
