#include "collect_coins_in_tree.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"
#include "vec.h"

int collect_the_coins(const int *coins, int n, int (*edges)[2]) {
    Vec *graph = xcalloc((size_t)n, sizeof *graph);
    int *degree = xcalloc((size_t)n, sizeof *degree), left = n - 1; /* left: number of edges */
    for (int i = 0; i < n - 1; i++) {
        int a = edges[i][0], b = edges[i][1];
        vec_push(&graph[a], b);
        vec_push(&graph[b], a);
        degree[a]++;
        degree[b]++;
    }
    int *leaves = xmalloc((size_t)n * sizeof *leaves), size = 0;
    for (int i = 0; i < n; i++) {
        if (degree[i] == 1 && coins[i] == 0) leaves[size++] = i;
    }
    for (int k = 0; k < size; k++) { /* branches without coins */
        int x = leaves[k];
        if (degree[x] == 0) continue;
        degree[x] = 0;
        left--;
        for (int i = 0; i < graph[x].len; i++) {
            int y = graph[x].data[i];
            if (degree[y] > 0 && --degree[y] == 1 && coins[y] == 0) leaves[size++] = y;
        }
    }
    for (int round = 0; round < 2; round++) { /* coins can be reached from two steps away */
        size = 0;
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) leaves[size++] = i;
        }
        for (int k = 0; k < size; k++) {
            int x = leaves[k];
            if (degree[x] == 0) continue;
            degree[x] = 0;
            left--;
            for (int i = 0; i < graph[x].len; i++) {
                int y = graph[x].data[i];
                if (degree[y] > 0) degree[y]--;
            }
        }
    }
    for (int i = 0; i < n; i++) vec_free(&graph[i]);
    free(graph);
    free(degree);
    free(leaves);
    return 2 * imax(0, left);
}
