#include "minimum_arrows.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int find_min_arrow_shots(int (*points)[2], int n) {
    int (*p)[2] = xmalloc((size_t)n * sizeof *p);
    memcpy(p, points, (size_t)n * sizeof *p);
    qsort(p, (size_t)n, sizeof *p, cmp_first);
    int arrows = 1, end = p[0][1]; /* end of the part shared by the current group */
    for (int i = 1; i < n; i++) {
        if (p[i][0] > end) {
            arrows++;
            end = p[i][1];
        } else {
            end = imin(end, p[i][1]);
        }
    }
    free(p);
    return arrows;
}
