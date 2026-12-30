#include "as_far_from_land.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int max_distance(int n, int grid[n][n]) {
    int *dist = xmalloc((size_t)(n * n) * sizeof *dist), *queue = xmalloc((size_t)(n * n) * sizeof *queue);
    int head = 0, tail = 0, best = 0;
    for (int i = 0; i < n * n; i++) {
        bool land = grid[i / n][i % n] == 1;
        dist[i] = land ? 0 : -1;
        if (land) queue[tail++] = i;
    }
    while (head < tail) {
        int cell = queue[head++];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r >= n || c >= n || dist[r * n + c] != -1) continue;
            dist[r * n + c] = dist[cell] + 1;
            best = dist[cell] + 1; /* distances never fall */
            queue[tail++] = r * n + c;
        }
    }
    free(dist);
    free(queue);
    return best == 0 ? -1 : best;
}
