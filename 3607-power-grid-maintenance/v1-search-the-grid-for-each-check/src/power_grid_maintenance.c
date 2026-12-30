#include "power_grid_maintenance.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

static int smallest_running(const Vec *near, int c, const bool *off, int start) {
    bool *seen = xcalloc((size_t)c + 1, sizeof *seen);
    int *queue = xmalloc((size_t)c * sizeof *queue), head = 0, tail = 0, best = -1;
    queue[tail++] = start;
    seen[start] = true;
    while (head < tail) {
        int x = queue[head++];
        if (!off[x] && (best < 0 || x < best)) best = x;
        for (int i = 0; i < near[x].len; i++) {
            int y = near[x].data[i];
            if (seen[y]) continue;
            seen[y] = true;
            queue[tail++] = y;
        }
    }
    free(seen);
    free(queue);
    return best;
}

Vec process_queries(int c, int (*connections)[2], int m, int (*queries)[2], int count) {
    Vec *near = xcalloc((size_t)c + 1, sizeof *near), answers = {0};
    for (int i = 0; i < m; i++) {
        vec_push(&near[connections[i][0]], connections[i][1]);
        vec_push(&near[connections[i][1]], connections[i][0]);
    }
    bool *off = xcalloc((size_t)c + 1, sizeof *off);
    for (int q = 0; q < count; q++) {
        int x = queries[q][1];
        if (queries[q][0] == 2) off[x] = true;
        else vec_push(&answers, off[x] ? smallest_running(near, c, off, x) : x);
    }
    for (int i = 0; i <= c; i++) vec_free(&near[i]);
    free(near);
    free(off);
    return answers;
}
