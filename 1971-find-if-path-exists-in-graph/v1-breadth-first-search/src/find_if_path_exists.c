#include "find_if_path_exists.h"

#include <stdbool.h>
#include <stdlib.h>

#include "vec.h"

bool valid_path(int n, int (*edges)[2], int count, int source, int destination) {
    Vec *graph = calloc((size_t)n, sizeof *graph);
    for (int i = 0; i < count; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    bool *seen = calloc((size_t)n, sizeof *seen);
    int *queue = malloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    seen[source] = true;
    queue[tail++] = source;
    while (head < tail && !seen[destination]) {
        const Vec *next = &graph[queue[head++]];
        for (int i = 0; i < next->len; i++) {
            if (seen[next->data[i]]) continue;
            seen[next->data[i]] = true;
            queue[tail++] = next->data[i];
        }
    }
    bool result = seen[destination];
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(seen);
    free(queue);
    return result;
}
