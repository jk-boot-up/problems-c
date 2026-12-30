#include "maximum_groups.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

int magnificent_sets(int n, int (*edges)[2], int m) {
    size_t size = (size_t)n + 1;
    Vec *near = xcalloc(size, sizeof *near);
    for (int e = 0; e < m; e++) {
        vec_push(&near[edges[e][0]], edges[e][1]);
        vec_push(&near[edges[e][1]], edges[e][0]);
    }
    int *best = xcalloc(size, sizeof *best); /* by the smallest node of the component */
    int *level = xmalloc(size * sizeof *level), *queue = xmalloc(size * sizeof *queue), total = 0;
    bool possible = true;
    for (int start = 1; start <= n && possible; start++) {
        memset(level, 0, size * sizeof *level);
        int smallest = start, tail = 0;
        queue[tail++] = start;
        level[start] = 1;
        for (int head = 0; head < tail; head++) {
            int node = queue[head];
            smallest = imin(smallest, node);
            for (int i = 0; i < near[node].len; i++) {
                int to = near[node].data[i];
                if (level[to] == level[node]) possible = false;
                if (level[to] > 0) continue;
                level[to] = level[node] + 1;
                queue[tail++] = to;
            }
        }
        best[smallest] = imax(best[smallest], level[queue[tail - 1]]);
    }
    for (int i = 0; i <= n; i++) {
        total += best[i];
        vec_free(&near[i]);
    }
    free(near);
    free(best);
    free(level);
    free(queue);
    return possible ? total : -1;
}
