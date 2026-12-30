#include "smallest_array_by_swapping.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void lexicographically_smallest_array(const int *nums, int n, int limit, int *out) {
    int (*by_value)[2] = xmalloc((size_t)n * sizeof *by_value); /* {value, index} */
    int *places = xmalloc((size_t)n * sizeof *places);
    for (int i = 0; i < n; i++) {
        by_value[i][0] = nums[i];
        by_value[i][1] = i;
    }
    qsort(by_value, (size_t)n, sizeof *by_value, cmp_first);
    for (int i = 0; i < n; i++) places[i] = by_value[i][1];
    for (int from = 0, to; from < n; from = to) {
        to = from + 1;
        while (to < n && by_value[to][0] - by_value[to - 1][0] <= limit) to++;
        sort_ints(places + from, to - from);
        for (int k = from; k < to; k++) out[places[k]] = by_value[k][0];
    }
    free(by_value);
    free(places);
}
