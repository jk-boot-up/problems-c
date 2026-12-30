#include "minimum_effort.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* The task with the smallest reserve (minimum - cost) first. */
static int by_reserve(const void *a, const void *b) {
    const int *x = a, *y = b;
    return (x[1] - x[0]) - (y[1] - y[0]);
}

int minimum_effort(int (*tasks)[2], int n) {
    int (*order)[2] = xmalloc((size_t)n * sizeof *order), need = 0;
    memcpy(order, tasks, (size_t)n * sizeof *order);
    qsort(order, (size_t)n, sizeof *order, by_reserve);
    for (int i = 0; i < n; i++) need = imax(order[i][1], need + order[i][0]);
    free(order);
    return need;
}
