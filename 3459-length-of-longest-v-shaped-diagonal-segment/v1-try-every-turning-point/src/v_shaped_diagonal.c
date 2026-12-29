#include "v_shaped_diagonal.h"

#include "util.h"

static const int DR[] = {1, 1, -1, -1}, DC[] = {1, -1, -1, 1}; /* clockwise */

/* Returns how many cells behind (r, c) in direction d fit, if the first one has to hold the expected number. */
static int arm(int m, int n, int grid[m][n], int r, int c, int d, int expected) {
    for (int length = 0;; length++, expected = 2 - expected) {
        r += DR[d];
        c += DC[d];
        if (r < 0 || c < 0 || r == m || c == n || grid[r][c] != expected) return length;
    }
}

int len_of_v_diagonal(int m, int n, int grid[m][n]) {
    int best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (grid[r][c] != 1) continue;
            best = imax(best, 1);
            for (int d = 0; d < 4; d++) {
                int first = arm(m, n, grid, r, c, d, 2);
                for (int k = 1; k <= first; k++) {
                    int second = arm(m, n, grid, r + k * DR[d], c + k * DC[d], (d + 1) % 4, k % 2 == 1 ? 0 : 2);
                    best = imax(best, 1 + imax(first, k + second));
                }
            }
        }
    }
    return best;
}
