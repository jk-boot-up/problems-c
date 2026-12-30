#include "battleships_in_board.h"

#include <stdbool.h>
#include <stdlib.h>

#include "alloc.h"

/* Marks the whole ship at this cell; returns false if there is none or it is marked already. */
static bool mark(int m, int n, char board[m][n + 1], bool seen[m][n], int r, int c) {
    if (r < 0 || c < 0 || r == m || c == n || seen[r][c] || board[r][c] == '.') return false;
    seen[r][c] = true;
    mark(m, n, board, seen, r + 1, c);
    mark(m, n, board, seen, r - 1, c);
    mark(m, n, board, seen, r, c + 1);
    mark(m, n, board, seen, r, c - 1);
    return true;
}

int count_battleships(int m, int n, char board[m][n + 1]) {
    bool (*seen)[n] = xcalloc((size_t)m, sizeof *seen);
    int ships = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) ships += mark(m, n, board, seen, r, c);
    }
    free(seen);
    return ships;
}
