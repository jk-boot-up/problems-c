#include "area_covering_ones.h"

#include "util.h"

int minimum_area(int m, int n, int grid[m][n]) {
    int top = m, bottom = -1, left = n, right = -1;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] == 0) continue;
            top = imin(top, r);
            bottom = r;
            left = imin(left, c);
            right = imax(right, c);
        }
    }
    return (bottom - top + 1) * (right - left + 1);
}
