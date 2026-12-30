#include "longest_increasing_path.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

static int dfs(int m, int n, int g[m][n], int memo[m][n], int r, int c) {
    if (memo[r][c] != 0) return memo[r][c];
    int best = 1;
    for (int d = 0; d < 4; d++) {
        int nr = r + DIRS[d][0], nc = c + DIRS[d][1];
        if (nr >= 0 && nr < m && nc >= 0 && nc < n && g[nr][nc] > g[r][c]) {
            best = imax(best, 1 + dfs(m, n, g, memo, nr, nc));
        }
    }
    return memo[r][c] = best;
}

int longest_increasing_path(int m, int n, int matrix[m][n]) {
    int best = 0;
    int (*memo)[n] = xcalloc((size_t)m, sizeof *memo);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, dfs(m, n, matrix, memo, r, c));
    }
    free(memo);
    return best;
}
