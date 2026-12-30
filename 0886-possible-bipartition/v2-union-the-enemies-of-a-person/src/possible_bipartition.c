#include "possible_bipartition.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

/* Puts b in one group with all other enemies of a. */
static void add_enemy(int *parent, int *enemy, int a, int b) {
    if (enemy[a] == 0) enemy[a] = b;
    else parent[find(parent, b)] = find(parent, enemy[a]);
}

bool possible_bipartition(int n, int (*dislikes)[2], int count) {
    int *parent = xmalloc(((size_t)n + 1) * sizeof *parent), *enemy = xcalloc((size_t)n + 1, sizeof *enemy);
    bool possible = true;
    for (int i = 0; i <= n; i++) parent[i] = i;
    for (int i = 0; i < count && possible; i++) {
        int a = dislikes[i][0], b = dislikes[i][1];
        possible = find(parent, a) != find(parent, b);
        add_enemy(parent, enemy, a, b);
        add_enemy(parent, enemy, b, a);
    }
    free(parent);
    free(enemy);
    return possible;
}
