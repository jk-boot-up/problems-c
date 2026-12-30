#include "collect_coins_in_tree.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

/* Returns the depth of the deepest coin below x (0 for x itself), or -1, and counts the edges that must be walked. */
static int deepest_coin(const Vec *graph, const int *coins, int x, int parent, int *walked) {
    int deepest = coins[x] == 1 ? 0 : -1;
    for (int i = 0; i < graph[x].len; i++) {
        int y = graph[x].data[i];
        if (y == parent) continue;
        int depth = deepest_coin(graph, coins, y, x, walked);
        *walked += depth >= 2;
        if (depth >= 0) deepest = imax(deepest, depth + 1);
    }
    return deepest;
}

int collect_the_coins(const int *coins, int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    for (int i = 0; i < n - 1; i++) {
        vec_push(&graph[edges[i][0]], edges[i][1]);
        vec_push(&graph[edges[i][1]], edges[i][0]);
    }
    int best = INT_MAX;
    for (int root = 0; root < n; root++) {
        int walked = 0;
        deepest_coin(graph, coins, root, -1, &walked);
        best = imin(best, 2 * walked);
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    return best;
}
