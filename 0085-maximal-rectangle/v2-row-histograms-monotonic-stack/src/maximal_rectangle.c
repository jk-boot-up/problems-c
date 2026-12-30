#include "maximal_rectangle.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

/* Largest rectangle inside bars of width 1; stack has room for n + 1 indices. */
static int largest(const int *h, int n, int *stack) {
    int best = 0, size = 0;
    for (int i = 0; i <= n; i++) {
        int cur = i == n ? 0 : h[i];
        while (size > 0 && h[stack[size - 1]] > cur) {
            int height = h[stack[--size]];
            int left = size == 0 ? -1 : stack[size - 1];
            best = imax(best, height * (i - left - 1));
        }
        stack[size++] = i;
    }
    return best;
}

int maximal_rectangle(int m, int n, char matrix[m][n + 1]) {
    int best = 0;
    int *heights = xcalloc((size_t)n, sizeof *heights), *stack = xmalloc((size_t)(n + 1) * sizeof *stack);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) heights[c] = matrix[r][c] == '1' ? heights[c] + 1 : 0;
        best = imax(best, largest(heights, n, stack));
    }
    free(heights);
    free(stack);
    return best;
}
