#include "number_of_provinces.h"

#include <stdlib.h>

#include "alloc.h"

static int find(int *parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]]; /* shorten the way for later */
        x = parent[x];
    }
    return x;
}

int find_circle_num(int n, int is_connected[n][n]) {
    int provinces = n;
    int *parent = xmalloc((size_t)n * sizeof *parent);
    for (int i = 0; i < n; i++) parent[i] = i;
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            if (is_connected[i][j] != 1) continue;
            int a = find(parent, i), b = find(parent, j);
            if (a == b) continue;
            parent[a] = b;
            provinces--;
        }
    }
    free(parent);
    return provinces;
}
