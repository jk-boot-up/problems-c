#include "max_events_attended.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

static int cmp_end(const void *a, const void *b) { return cmp_int((const int *)a + 1, (const int *)b + 1); }

static int find(int *next, int d) {
    while (next[d] != d) d = next[d] = next[next[d]];
    return d;
}

int max_events(int (*events)[2], int n) {
    int (*e)[2] = xmalloc((size_t)n * sizeof *e), attended = 0;
    memcpy(e, events, (size_t)n * sizeof *e);
    qsort(e, (size_t)n, sizeof *e, cmp_end);
    int days = e[n - 1][1] + 2, *next = xmalloc((size_t)days * sizeof *next); /* leads to the first free day */
    for (int d = 0; d < days; d++) next[d] = d;
    for (int i = 0; i < n; i++) {
        int day = find(next, e[i][0]);
        if (day > e[i][1]) continue;
        attended++;
        next[day] = day + 1;
    }
    free(e);
    free(next);
    return attended;
}
