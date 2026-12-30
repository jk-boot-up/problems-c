#include "as_far_from_land.h"

#include <limits.h>
#include <stdlib.h>

#include "alloc.h"
#include "util.h"

int max_distance(int n, int grid[n][n]) {
    int *land = xmalloc((size_t)(n * n) * sizeof *land), size = 0, best = -1;
    for (int i = 0; i < n * n; i++) {
        if (grid[i / n][i % n] == 1) land[size++] = i;
    }
    for (int r = 0; r < n && size > 0; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 1) continue;
            int nearest = INT_MAX;
            for (int i = 0; i < size; i++) nearest = imin(nearest, abs(land[i] / n - r) + abs(land[i] % n - c));
            best = imax(best, nearest);
        }
    }
    free(land);
    return best;
}
