#include "largest_color_value.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

int largest_path_value(const char *colors, int (*edges)[2], int m) {
    int n = (int)strlen(colors), tail = 0, best = 0;
    Vec *next = xcalloc((size_t)n, sizeof *next);
    int *open = xcalloc((size_t)n, sizeof *open), *queue = xmalloc((size_t)n * sizeof *queue); /* open: missing predecessors */
    int (*count)[26] = xcalloc((size_t)n, sizeof *count); /* largest numbers on paths that end at each node */
    for (int i = 0; i < m; i++) {
        vec_push(&next[edges[i][0]], edges[i][1]);
        open[edges[i][1]]++;
    }
    for (int u = 0; u < n; u++) {
        if (open[u] == 0) queue[tail++] = u;
    }
    for (int head = 0; head < tail; head++) {
        int u = queue[head];
        best = imax(best, ++count[u][colors[u] - 'a']);
        for (int i = 0; i < next[u].len; i++) {
            int v = next[u].data[i];
            for (int c = 0; c < 26; c++) count[v][c] = imax(count[v][c], count[u][c]);
            if (--open[v] == 0) queue[tail++] = v;
        }
    }
    for (int u = 0; u < n; u++) vec_free(&next[u]);
    free(next);
    free(open);
    free(queue);
    free(count);
    return tail == n ? best : -1;
}
