#include "spiral_matrix.h"

#include <stdlib.h>

#include "alloc.h"

int *spiral_order(int m, int n, int matrix[m][n]) {
    int *out = xmalloc((size_t)(m * n) * sizeof *out), k = 0;
    int top = 0, bottom = m - 1, left = 0, right = n - 1;
    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; c++) out[k++] = matrix[top][c];
        top++;
        for (int r = top; r <= bottom; r++) out[k++] = matrix[r][right];
        right--;
        if (top <= bottom) {
            for (int c = right; c >= left; c--) out[k++] = matrix[bottom][c];
            bottom--;
        }
        if (left <= right) {
            for (int r = bottom; r >= top; r--) out[k++] = matrix[r][left];
            left++;
        }
    }
    return out;
}
