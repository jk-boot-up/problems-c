#include "minesweeper.h"

#include <stdlib.h>

#include "alloc.h"
#include "util.h"

void update_board(int m, int n, char board[m][n + 1], int row, int col) {
    if (board[row][col] == 'M') {
        board[row][col] = 'X';
        return;
    }
    int *queue = xmalloc((size_t)(m * n) * sizeof *queue), head = 0, tail = 0;
    queue[tail++] = row * n + col;
    board[row][col] = 'B';
    while (head < tail) {
        int r = queue[head] / n, c = queue[head] % n, mines = 0, old_tail = tail;
        head++;
        for (int i = imax(0, r - 1); i <= imin(r + 1, m - 1); i++) {
            for (int j = imax(0, c - 1); j <= imin(c + 1, n - 1); j++) {
                if (board[i][j] == 'M') mines++;
                if (board[i][j] == 'E') queue[tail++] = i * n + j;
            }
        }
        if (mines > 0) {
            board[r][c] = (char)('0' + mines);
            tail = old_tail; /* the neighbours stay hidden */
        }
        for (int k = old_tail; k < tail; k++) board[queue[k] / n][queue[k] % n] = 'B';
    }
    free(queue);
}
