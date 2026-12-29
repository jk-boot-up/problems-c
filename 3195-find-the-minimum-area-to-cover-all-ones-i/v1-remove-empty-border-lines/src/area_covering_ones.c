#include "area_covering_ones.h"

#include <stdbool.h>

static bool is_empty(int m, int n, int grid[m][n], int top, int bottom, int left, int right) {
    for (int r = top; r <= bottom; r++) {
        for (int c = left; c <= right; c++) {
            if (grid[r][c] == 1) return false;
        }
    }
    return true;
}

int minimum_area(int m, int n, int grid[m][n]) {
    int top = 0, bottom = m - 1, left = 0, right = n - 1;
    while (is_empty(m, n, grid, top, top, left, right)) top++;
    while (is_empty(m, n, grid, bottom, bottom, left, right)) bottom--;
    while (is_empty(m, n, grid, top, bottom, left, left)) left++;
    while (is_empty(m, n, grid, top, bottom, right, right)) right--;
    return (bottom - top + 1) * (right - left + 1);
}
