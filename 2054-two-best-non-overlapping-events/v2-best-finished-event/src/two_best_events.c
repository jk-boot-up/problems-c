#include "two_best_events.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int by_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

int max_two_events(int (*events)[3], int n) {
    size_t size = (size_t)n * sizeof *events;
    int (*starting)[3] = xmalloc(size), (*ending)[3] = xmalloc(size); /* sorted by start and by end */
    memcpy(starting, events, size);
    memcpy(ending, events, size);
    qsort(starting, (size_t)n, sizeof *starting, cmp_first);
    qsort(ending, (size_t)n, sizeof *ending, by_end);
    int best = 0, finished = 0; /* finished: best event that ended before */
    for (int i = 0, next = 0; i < n; i++) {
        for (; ending[next][1] < starting[i][0]; next++) finished = imax(finished, ending[next][2]);
        best = imax(best, finished + starting[i][2]);
    }
    free(starting);
    free(ending);
    return best;
}
