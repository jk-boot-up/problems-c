#include "network_delay_time.h"

#include <limits.h>
#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "heap.h"
#include "vec.h"

int network_delay_time(int (*times)[3], int count, int n, int k) {
    Vec *lines = xcalloc((size_t)n + 1, sizeof *lines); /* lines[u] = the rows that begin at u */
    for (int i = 0; i < count; i++) vec_push(&lines[times[i][0]], i);
    int *dist = xmalloc((size_t)(n + 1) * sizeof *dist);
    for (int i = 0; i <= n; i++) dist[i] = INT_MAX;
    dist[k] = 0;
    bool *done = xcalloc((size_t)n + 1, sizeof *done);
    int settled = 0, latest = 0;
    Heap heap = {0}; /* arrival time -> node */
    heap_push(&heap, 0, 0, k);
    while (heap.len > 0) {
        HeapItem cur = heap_pop(&heap);
        int u = (int)cur.value;
        if (done[u]) continue;
        done[u] = true;
        settled++;
        latest = (int)cur.key;
        for (int i = 0; i < lines[u].len; i++) {
            const int *t = times[lines[u].data[i]];
            if (latest + t[2] >= dist[t[1]]) continue;
            dist[t[1]] = latest + t[2];
            heap_push(&heap, dist[t[1]], 0, t[1]);
        }
    }
    for (int i = 0; i <= n; i++) vec_free(&lines[i]);
    free(lines);
    free(dist);
    free(done);
    heap_free(&heap);
    return settled == n ? latest : -1;
}
