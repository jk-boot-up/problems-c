#include "path_with_maximum_gold.h"

#include "util.h"

static int dfs(int m, int n, int g[m][n], int r, int c) {
    if (r < 0 || c < 0 || r >= m || c >= n || g[r][c] == 0) return 0;
    int gold = g[r][c];
    g[r][c] = 0; /* used */
    int vertical = imax(dfs(m, n, g, r + 1, c), dfs(m, n, g, r - 1, c));
    int horizontal = imax(dfs(m, n, g, r, c + 1), dfs(m, n, g, r, c - 1));
    g[r][c] = gold;
    return gold + imax(vertical, horizontal);
}

int get_maximum_gold(int m, int n, int grid[m][n]) {
    int best = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) best = imax(best, dfs(m, n, grid, r, c));
    }
    return best;
}
