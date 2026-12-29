#include "battleships_in_board.h"

int count_battleships(int m, int n, char board[m][n + 1]) {
    int count = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (board[r][c] != 'X') continue;
            if (r > 0 && board[r - 1][c] == 'X') continue; /* not the first cell of its ship */
            if (c > 0 && board[r][c - 1] == 'X') continue;
            count++;
        }
    }
    return count;
}
