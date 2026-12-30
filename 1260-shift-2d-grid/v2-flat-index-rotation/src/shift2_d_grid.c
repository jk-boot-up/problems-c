#include "shift2_d_grid.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"

void shift_grid(int m, int n, int grid[m][n], int k) {
    int total = m * n, *flat = xmalloc((size_t)total * sizeof *flat);
    for (int i = 0; i < total; i++) flat[(i + k) % total] = grid[i / n][i % n];
    memcpy(grid, flat, (size_t)total * sizeof *flat);
    free(flat);
}
