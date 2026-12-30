#include "intersection_size_two.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Orders by rising end, then by falling start. */
static int cmp_interval(const void *a, const void *b) {
    int end = cmp_int((const int *)a + 1, (const int *)b + 1);
    return end != 0 ? end : cmp_int(b, a);
}

int intersection_size_two(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), size = 0;
    int second = -1, last = -1; /* the two largest chosen points */
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_interval);
    for (int i = 0; i < n; i++) {
        int start = sorted[i][0], end = sorted[i][1];
        if (start <= second) continue;
        size += start <= last ? 1 : 2;
        second = start <= last ? last : end - 1;
        last = end;
    }
    free(sorted);
    return size;
}
