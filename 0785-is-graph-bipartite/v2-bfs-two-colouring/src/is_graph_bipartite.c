#include "is_graph_bipartite.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"
#include "vec.h"

bool is_bipartite(const Vec *graph, int n) {
    int *color = xcalloc((size_t)n, sizeof *color); /* 0 = uncoloured, 1 / -1 = the two sides */
    int *queue = xmalloc((size_t)n * sizeof *queue), head = 0, tail = 0;
    bool ok = true;
    for (int s = 0; s < n && ok; s++) {
        if (color[s] != 0) continue;
        color[s] = 1;
        queue[tail++] = s;
        while (head < tail && ok) {
            int u = queue[head++];
            for (int i = 0; i < graph[u].len; i++) {
                int v = graph[u].data[i];
                if (color[v] == color[u]) ok = false;
                if (color[v] != 0) continue;
                color[v] = -color[u];
                queue[tail++] = v;
            }
        }
    }
    free(color);
    free(queue);
    return ok;
}
