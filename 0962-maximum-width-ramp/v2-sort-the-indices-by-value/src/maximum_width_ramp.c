#include "maximum_width_ramp.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static int by_value_and_index(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(p, q) : cmp_int(p + 1, q + 1);
}

int max_width_ramp(const int *nums, int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order), best = 0, first = n; /* {value, index} */
    for (int i = 0; i < n; i++) {
        order[i][0] = nums[i];
        order[i][1] = i;
    }
    qsort(order, (size_t)n, sizeof *order, by_value_and_index);
    for (int k = 0; k < n; k++) {
        best = imax(best, order[k][1] - first);
        first = imin(first, order[k][1]);
    }
    free(order);
    return best;
}
