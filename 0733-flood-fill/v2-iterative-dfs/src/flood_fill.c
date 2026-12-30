#include "flood_fill.h"

#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

void flood_fill(int m, int n, int image[m][n], int sr, int sc, int color) {
    int old = image[sr][sc], size = 0;
    if (old == color) return;
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack);
    image[sr][sc] = color;
    stack[size++] = sr * n + sc;
    while (size > 0) {
        int cell = stack[--size];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r < 0 || r >= m || c < 0 || c >= n || image[r][c] != old) continue;
            image[r][c] = color;
            stack[size++] = r * n + c;
        }
    }
    free(stack);
}
