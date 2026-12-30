#include "surrounded_regions.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

void solve(int m, int n, char board[m][n + 1]) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *region = xmalloc((size_t)(m * n) * sizeof *region); /* cell (r, c) is stored as r * n + c */
    for (int start = 0; start < m * n; start++) {
        if (board[start / n][start % n] != 'O' || seen[start]) continue;
        int size = 0;
        bool border = false;
        region[size++] = start;
        seen[start] = true;
        for (int i = 0; i < size; i++) { /* the region grows while we walk over it */
            int r = region[i] / n, c = region[i] % n;
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) border = true;
            for (int d = 0; d < 4; d++) {
                int a = r + DIRS[d][0], b = c + DIRS[d][1];
                if (a < 0 || b < 0 || a == m || b == n || board[a][b] != 'O' || seen[a * n + b]) continue;
                seen[a * n + b] = true;
                region[size++] = a * n + b;
            }
        }
        for (int i = 0; i < size && !border; i++) board[region[i] / n][region[i] % n] = 'X';
    }
    free(seen);
    free(region);
}
