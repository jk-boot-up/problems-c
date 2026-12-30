#include "maximum_building_height.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

int max_building(int n, int (*restrictions)[2], int count) {
    int r = count + 1, (*limit)[2] = xmalloc((size_t)r * sizeof *limit);
    limit[0][0] = 1;
    limit[0][1] = 0;
    if (count > 0) memcpy(limit + 1, restrictions, (size_t)count * sizeof *limit);
    qsort(limit, (size_t)r, sizeof *limit, cmp_first);
    for (int i = 1; i < r; i++) limit[i][1] = imin(limit[i][1], limit[i - 1][1] + limit[i][0] - limit[i - 1][0]);
    int best = limit[r - 1][1] + n - limit[r - 1][0];
    for (int i = r - 2; i >= 0; i--) {
        int distance = limit[i + 1][0] - limit[i][0];
        limit[i][1] = imin(limit[i][1], limit[i + 1][1] + distance);
        best = imax(best, (limit[i][1] + limit[i + 1][1] + distance) / 2);
    }
    free(limit);
    return best;
}
