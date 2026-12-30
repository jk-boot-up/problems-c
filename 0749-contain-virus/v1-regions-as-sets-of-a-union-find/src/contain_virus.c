#include "contain_virus.h"

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

typedef struct {
    int m, n, *cell, *parent; /* cell: 1 infected, 0 healthy, -1 isolated */
} Grid;

static int find(int *parent, int x) {
    while (parent[x] != x) x = parent[x] = parent[parent[x]];
    return x;
}

static void join_regions(Grid *g) {
    for (int i = 0; i < g->m * g->n; i++) g->parent[i] = i;
    for (int i = 0; i < g->m * g->n; i++) {
        if (g->cell[i] != 1) continue;
        if (i >= g->n && g->cell[i - g->n] == 1) g->parent[find(g->parent, i)] = find(g->parent, i - g->n);
        if (i % g->n > 0 && g->cell[i - 1] == 1) g->parent[find(g->parent, i)] = find(g->parent, i - 1);
    }
}

/* Writes the regions of the four neighbours, or -1 for those that are not infected. */
static void regions_around(Grid *g, int i, int around[4]) {
    static const int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}};
    for (int d = 0; d < 4; d++) {
        int r = i / g->n + DIRS[d][0], c = i % g->n + DIRS[d][1];
        bool infected = r >= 0 && c >= 0 && r < g->m && c < g->n && g->cell[r * g->n + c] == 1;
        around[d] = infected ? find(g->parent, r * g->n + c) : -1;
    }
}

int contain_virus(int m, int n, int is_infected[m][n]) {
    int size = m * n, total = 0;
    Grid g = {m, n, copy_ints(is_infected[0], size), xmalloc((size_t)size * sizeof(int))};
    int *next = xmalloc((size_t)size * sizeof *next), *threatened = xmalloc((size_t)size * sizeof *threatened);
    int *walls = xmalloc((size_t)size * sizeof *walls), around[4];
    while (true) {
        join_regions(&g);
        memset(threatened, 0, (size_t)size * sizeof *threatened);
        memset(walls, 0, (size_t)size * sizeof *walls);
        for (int i = 0; i < size; i++) {
            if (g.cell[i] != 0) continue;
            regions_around(&g, i, around);
            for (int d = 0; d < 4; d++) {
                if (around[d] < 0) continue;
                walls[around[d]]++;
                bool known = false;
                for (int e = 0; e < d; e++) known |= around[e] == around[d];
                if (!known) threatened[around[d]]++;
            }
        }
        int worst = 0;
        for (int i = 0; i < size; i++) {
            if (threatened[i] > threatened[worst]) worst = i;
        }
        if (threatened[worst] == 0) break;
        total += walls[worst];
        for (int i = 0; i < size; i++) {
            next[i] = g.cell[i] == 1 && find(g.parent, i) == worst ? -1 : g.cell[i];
            if (g.cell[i] != 0) continue;
            regions_around(&g, i, around);
            for (int d = 0; d < 4; d++) {
                if (around[d] >= 0 && around[d] != worst) next[i] = 1;
            }
        }
        memcpy(g.cell, next, (size_t)size * sizeof *next);
    }
    free(g.cell);
    free(g.parent);
    free(next);
    free(threatened);
    free(walls);
    return total;
}
