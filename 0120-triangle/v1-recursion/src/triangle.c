#include "triangle.h"

#include "util.h"

static int best(int *const *triangle, int n, int row, int i) {
    if (row == n) return 0;
    return triangle[row][i] + imin(best(triangle, n, row + 1, i), best(triangle, n, row + 1, i + 1));
}

int minimum_total(int *const *triangle, int n) {
    return best(triangle, n, 0, 0);
}
