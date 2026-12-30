#include "delete_and_earn.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Returns the most points with these d different values, which are sorted. */
static int best_from(const int *values, const int *points, int d) {
    if (d <= 0) return 0;
    int next = d > 1 && values[1] == values[0] + 1 ? 2 : 1;
    return imax(points[0] + best_from(values + next, points + next, d - next), best_from(values + 1, points + 1, d - 1));
}

int delete_and_earn(const int *nums, int n) {
    int *values = copy_ints(nums, n), *points = xcalloc((size_t)n, sizeof *points), d = 0;
    sort_ints(values, n);
    for (int i = 0; i < n; i++) {
        int x = values[i];
        if (d == 0 || values[d - 1] != x) values[d++] = x;
        points[d - 1] += x;
    }
    int best = best_from(values, points, d);
    free(values);
    free(points);
    return best;
}
