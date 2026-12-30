#include "two_city_scheduling.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* First those who save the most by going to A. */
static int by_difference(const void *a, const void *b) {
    const int *p = a, *q = b;
    int x = p[0] - p[1], y = q[0] - q[1];
    return cmp_int(&x, &y);
}

int two_city_sched_cost(int (*costs)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), total = 0;
    memcpy(sorted, costs, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_difference);
    for (int i = 0; i < n; i++) total += sorted[i][i < n / 2 ? 0 : 1];
    free(sorted);
    return total;
}
