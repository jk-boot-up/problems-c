#include "max_events_attended.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "heap.h"
#include "util.h"

int max_events(int (*events)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), attended = 0;
    memcpy(e, events, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_first);
    Heap ends = {0}; /* last days of the open events */
    for (int i = 0, day = 0; i < n || ends.len > 0;) {
        if (ends.len == 0) day = imax(day, e[i][0]);
        for (; i < n && e[i][0] <= day; i++) heap_push(&ends, e[i][1], 0, 0);
        while (ends.len > 0 && heap_top(&ends).key < day) heap_pop(&ends);
        if (ends.len == 0) continue;
        heap_pop(&ends);
        attended++;
        day++;
    }
    free(e);
    heap_free(&ends);
    return attended;
}
