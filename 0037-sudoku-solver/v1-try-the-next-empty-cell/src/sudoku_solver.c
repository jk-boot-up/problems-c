#include "sudoku_solver.h"

#include <stdbool.h>

static bool fits(char board[9][10], int r, int c, char digit) {
    for (int k = 0; k < 9; k++) {
        if (board[r][k] == digit || board[k][c] == digit) return false;
        if (board[r / 3 * 3 + k / 3][c / 3 * 3 + k % 3] == digit) return false;
    }
    return true;
}

static bool solve(char board[9][10], int cell) {
    if (cell == 81) return true;
    int r = cell / 9, c = cell % 9;
    if (board[r][c] != '.') return solve(board, cell + 1);
    for (char digit = '1'; digit <= '9'; digit++) {
        if (!fits(board, r, c, digit)) continue;
        board[r][c] = digit;
        if (solve(board, cell + 1)) return true;
        board[r][c] = '.';
    }
    return false;
}

void solve_sudoku(char board[9][10]) {
    solve(board, 0);
}
