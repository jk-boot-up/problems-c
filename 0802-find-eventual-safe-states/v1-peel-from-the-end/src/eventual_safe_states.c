#include "eventual_safe_states.h"

#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

Vec eventual_safe_nodes(const Vec *graph, int n) {
    Vec *before = xcalloc((size_t)n, sizeof *before), out = {0};
    int *open = xmalloc((size_t)n * sizeof *open); /* edges to nodes that are not known to be safe */
    int *safe = xmalloc((size_t)n * sizeof *safe), tail = 0;
    for (int i = 0; i < n; i++) {
        open[i] = graph[i].len;
        for (int k = 0; k < graph[i].len; k++) vec_push(&before[graph[i].data[k]], i);
        if (open[i] == 0) safe[tail++] = i;
    }
    for (int head = 0; head < tail; head++) {
        const Vec *list = &before[safe[head]];
        for (int k = 0; k < list->len; k++) {
            if (--open[list->data[k]] == 0) safe[tail++] = list->data[k];
        }
    }
    for (int i = 0; i < n; i++) {
        if (open[i] == 0) vec_push(&out, i);
        vec_free(&before[i]);
    }
    free(before);
    free(open);
    free(safe);
    return out;
}
