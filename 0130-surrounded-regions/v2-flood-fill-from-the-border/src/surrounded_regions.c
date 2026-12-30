#include "surrounded_regions.h"

#include <stdlib.h>

#include "alloc.h"

static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

void solve(int m, int n, char board[m][n + 1]) {
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack), top = 0; /* cell (r, c) is stored as r * n + c */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if ((r == 0 || c == 0 || r == m - 1 || c == n - 1) && board[r][c] == 'O') {
                board[r][c] = '#'; /* safe */
                stack[top++] = r * n + c;
            }
        }
    }
    while (top > 0) {
        int cell = stack[--top];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r >= 0 && r < m && c >= 0 && c < n && board[r][c] == 'O') {
                board[r][c] = '#';
                stack[top++] = r * n + c;
            }
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) board[r][c] = board[r][c] == '#' ? 'O' : 'X';
    }
    free(stack);
}
