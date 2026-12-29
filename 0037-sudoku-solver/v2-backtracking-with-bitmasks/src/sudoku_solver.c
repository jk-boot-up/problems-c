#include "sudoku_solver.h"

#include <stdbool.h>

typedef struct {
    int rows[9], cols[9], boxes[9]; /* one bit per digit in use */
    int empty[81], count;           /* the empty cells */
} State;

static void toggle(State *s, int r, int c, int d) {
    s->rows[r] ^= 1 << d;
    s->cols[c] ^= 1 << d;
    s->boxes[r / 3 * 3 + c / 3] ^= 1 << d;
}

static bool solve(char board[9][10], State *s, int k) {
    if (k == s->count) return true;
    int r = s->empty[k] / 9, c = s->empty[k] % 9;
    int used = s->rows[r] | s->cols[c] | s->boxes[r / 3 * 3 + c / 3];
    for (int d = 0; d < 9; d++) {
        if (used >> d & 1) continue;
        toggle(s, r, c, d);
        board[r][c] = (char)('1' + d);
        if (solve(board, s, k + 1)) return true;
        toggle(s, r, c, d);
    }
    board[r][c] = '.';
    return false;
}

void solve_sudoku(char board[9][10]) {
    State s = {0};
    for (int r = 0; r < 9; r++) {
        for (int c = 0; c < 9; c++) {
            if (board[r][c] == '.') s.empty[s.count++] = 9 * r + c;
            else toggle(&s, r, c, board[r][c] - '1');
        }
    }
    solve(board, &s, 0);
}
