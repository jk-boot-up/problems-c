#include "possible_bipartition.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

bool possible_bipartition(int n, int (*dislikes)[2], int count) {
    size_t size = (size_t)n + 1;
    Vec *graph = xcalloc(size, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[dislikes[i][0]], dislikes[i][1]);
        vec_push(&graph[dislikes[i][1]], dislikes[i][0]);
    }
    int *color = xcalloc(size, sizeof *color), *queue = xmalloc(size * sizeof *queue), head = 0, tail = 0; /* 0, 1 or -1 */
    bool possible = true;
    for (int i = 1; i <= n && possible; i++) {
        if (color[i] != 0) continue;
        color[i] = 1;
        queue[tail++] = i;
        while (head < tail && possible) {
            int x = queue[head++];
            for (int k = 0; k < graph[x].len; k++) {
                int y = graph[x].data[k];
                if (color[y] == color[x]) possible = false;
                if (color[y] != 0) continue;
                color[y] = -color[x];
                queue[tail++] = y;
            }
        }
    }
    for (int i = 0; i <= n; i++) vec_free(&graph[i]);
    free(graph);
    free(color);
    free(queue);
    return possible;
}
