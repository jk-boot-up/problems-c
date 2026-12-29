#include "closest_to_zero.h"

#include <stdlib.h>

#include "util.h"

static int by_distance(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return abs(x) != abs(y) ? abs(x) - abs(y) : (x < y) - (x > y);
}

int find_closest_number(const int *nums, int n) {
    int *sorted = copy_ints(nums, n);
    qsort(sorted, (size_t)n, sizeof *sorted, by_distance);
    int closest = sorted[0];
    free(sorted);
    return closest;
}
