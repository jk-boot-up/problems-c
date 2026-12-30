#include "number_of_enclaves.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

int num_enclaves(int m, int n, int grid[m][n]) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack), size = 0, count = 0;
    for (int i = 0; i < m * n; i++) {
        int r = i / n, c = i % n;
        count += grid[r][c];
        if (grid[r][c] == 0 || (r > 0 && c > 0 && r < m - 1 && c < n - 1)) continue;
        seen[i] = true;
        stack[size++] = i;
    }
    while (size > 0) {
        int cell = stack[--size];
        count--; /* not enclosed */
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || c < 0 || r >= m || c >= n || grid[r][c] == 0 || seen[r * n + c]) continue;
            seen[r * n + c] = true;
            stack[size++] = r * n + c;
        }
    }
    free(seen);
    free(stack);
    return count;
}
