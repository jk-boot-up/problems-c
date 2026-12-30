#include "car_pooling.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

static int by_start(const void *a, const void *b) {
    return cmp_int((const int *)a + 1, (const int *)b + 1);
}

bool car_pooling(int (*trips)[3], int n, int capacity) {
    int (*sorted)[3] = xmalloc((size_t)n * sizeof *sorted), passengers = 0;
    Heap running = {0}; /* end and passengers of each running trip */
    memcpy(sorted, trips, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, by_start);
    for (int i = 0; i < n && passengers <= capacity; i++) {
        while (running.len > 0 && heap_top(&running).key <= sorted[i][1]) passengers -= (int)heap_pop(&running).value;
        passengers += sorted[i][0];
        heap_push(&running, sorted[i][2], 0, sorted[i][0]);
    }
    free(sorted);
    heap_free(&running);
    return passengers <= capacity;
}
