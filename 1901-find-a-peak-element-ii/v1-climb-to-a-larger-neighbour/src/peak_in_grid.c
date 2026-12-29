#include "peak_in_grid.h"

#include <stdbool.h>

void find_peak_grid(int m, int n, int mat[m][n], int out[2]) {
    int r = 0, c = 0;
    while (true) {
        int x = mat[r][c];
        if (r > 0 && mat[r - 1][c] > x) r--;
        else if (r + 1 < m && mat[r + 1][c] > x) r++;
        else if (c > 0 && mat[r][c - 1] > x) c--;
        else if (c + 1 < n && mat[r][c + 1] > x) c++;
        else break;
    }
    out[0] = r;
    out[1] = c;
}
