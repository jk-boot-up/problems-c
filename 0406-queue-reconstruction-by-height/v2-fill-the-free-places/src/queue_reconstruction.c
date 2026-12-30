#include "queue_reconstruction.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

/* From small to tall; for equal heights, the larger k first. */
static int small_first(const void *a, const void *b) {
    const int *p = a, *q = b;
    return p[0] != q[0] ? cmp_int(&p[0], &q[0]) : cmp_int(&q[1], &p[1]);
}

void reconstruct_queue(int (*people)[2], int n, int (*queue)[2]) {
    int (*sorted)[2] = xmalloc((size_t)n * sizeof *sorted);
    bool *taken = xcalloc((size_t)n, sizeof *taken);
    memcpy(sorted, people, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, small_first);
    for (int i = 0; i < n; i++) {
        int place = 0;
        for (int skip = sorted[i][1]; skip > 0 || taken[place]; place++) skip -= !taken[place];
        taken[place] = true;
        memcpy(queue[place], sorted[i], sizeof *queue);
    }
    free(sorted);
    free(taken);
}
