#include "write_letter_y.h"

#include <stdbool.h>

#include "util.h"

int minimum_operations_to_write_y(int n, int grid[n][n]) {
    int best = n * n;
    for (int a = 0; a < 3; a++) {
        for (int b = 0; b < 3; b++) {
            if (a == b) continue;
            int changes = 0;
            for (int r = 0; r < n; r++) {
                for (int c = 0; c < n; c++) {
                    bool y = r > n / 2 ? c == n / 2 : c == r || c + r == n - 1;
                    changes += grid[r][c] != (y ? a : b);
                }
            }
            best = imin(best, changes);
        }
    }
    return best;
}
