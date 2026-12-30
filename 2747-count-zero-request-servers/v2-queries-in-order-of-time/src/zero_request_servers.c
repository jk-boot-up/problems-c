#include "zero_request_servers.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void count_servers(int n, int (*logs)[2], int m, int x, const int *queries, int count, int *out) {
    int (*by_time)[2] = xmalloc((size_t)m * sizeof *by_time), (*order)[2] = xmalloc((size_t)count * sizeof *order);
    for (int j = 0; j < m; j++) { /* {time, server} */
        by_time[j][0] = logs[j][1];
        by_time[j][1] = logs[j][0];
    }
    for (int i = 0; i < count; i++) { /* {time, index of the query} */
        order[i][0] = queries[i];
        order[i][1] = i;
    }
    qsort(by_time, (size_t)m, sizeof *by_time, cmp_first);
    qsort(order, (size_t)count, sizeof *order, cmp_first);
    int *requests = xcalloc((size_t)n + 1, sizeof *requests), from = 0, to = 0, active = 0; /* per server in the window */
    for (int i = 0; i < count; i++) {
        int time = order[i][0];
        for (; to < m && by_time[to][0] <= time; to++) active += requests[by_time[to][1]]++ == 0;
        for (; from < to && by_time[from][0] < time - x; from++) active -= --requests[by_time[from][1]] == 0;
        out[order[i][1]] = n - active;
    }
    free(by_time);
    free(order);
    free(requests);
}
