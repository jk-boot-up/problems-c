#include "events_by_value.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int best(int (*events)[3], int n, int busy_until, int k) {
    if (n == 0 || k == 0) return 0;
    int skip = best(events + 1, n - 1, busy_until, k);
    if (events[0][0] <= busy_until) return skip;
    return imax(skip, events[0][2] + best(events + 1, n - 1, events[0][1], k - 1));
}

int max_value(int (*events)[3], int n, int k) {
    int (*sorted)[3] = xmalloc((size_t)n * sizeof *sorted);
    memcpy(sorted, events, (size_t)n * sizeof *sorted);
    qsort(sorted, (size_t)n, sizeof *sorted, cmp_first);
    int result = best(sorted, n, 0, k);
    free(sorted);
    return result;
}
