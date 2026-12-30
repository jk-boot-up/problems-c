#include "intersection_size_two.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* Orders by falling start, then by rising end. */
static int cmp_interval(const void *a, const void *b) {
    int start = cmp_int(b, a);
    return start != 0 ? start : cmp_int((const int *)a + 1, (const int *)b + 1);
}

int intersection_size_two(int (*intervals)[2], int n) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted), *needed = xmalloc((size_t)n * sizeof *needed), size = 0;
    memcpy(sorted, intervals, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_interval);
    for (int i = 0; i < n; i++) needed[i] = 2;
    for (int i = 0; i < n; i++) {
        int amount = needed[i];
        size += amount;
        for (int point = sorted[i][0]; point < sorted[i][0] + amount; point++) {
            for (int j = i; j < n; j++) needed[j] -= needed[j] > 0 && point <= sorted[j][1];
        }
    }
    free(sorted);
    free(needed);
    return size;
}
