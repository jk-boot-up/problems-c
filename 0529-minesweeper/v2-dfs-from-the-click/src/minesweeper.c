#include "minesweeper.h"

#include "util.h"

static void reveal(int m, int n, char board[m][n + 1], int r, int c) {
    if (r < 0 || c < 0 || r == m || c == n || board[r][c] != 'E') return;
    int mines = 0;
    for (int i = imax(0, r - 1); i <= imin(r + 1, m - 1); i++) {
        for (int j = imax(0, c - 1); j <= imin(c + 1, n - 1); j++) mines += board[i][j] == 'M';
    }
    if (mines > 0) {
        board[r][c] = (char)('0' + mines);
        return;
    }
    board[r][c] = 'B';
    for (int i = r - 1; i <= r + 1; i++) {
        for (int j = c - 1; j <= c + 1; j++) reveal(m, n, board, i, j);
    }
}

void update_board(int m, int n, char board[m][n + 1], int row, int col) {
    if (board[row][col] == 'M') board[row][col] = 'X';
    else reveal(m, n, board, row, col);
}
