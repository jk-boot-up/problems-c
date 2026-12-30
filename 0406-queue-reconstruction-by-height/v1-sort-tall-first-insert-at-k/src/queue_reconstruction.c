#include "queue_reconstruction.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* From tall to small; for equal heights, the smaller k first. */
static int tall_first(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(&q[0], &p[0]) : cmp_int(&p[1], &q[1]);
}

void reconstruct_queue(int (*people)[2], int n, int (*queue)[2]) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, people, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, tall_first);
    for (int i = 0; i < n; i++) {
        int at = sorted[i][1];
        memmove(queue + at + 1, queue + at, (size_t)(i - at) * sizeof *queue);
        memcpy(queue[at], sorted[i], sizeof *queue);
    }
    free(sorted);
}
