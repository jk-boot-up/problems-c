#include "game_of_life.h"

#include "util.h"

void game_of_life(int m, int n, int board[m][n]) {
    /* bit 0 is the current state, bit 1 the next one */
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int live = -(board[i][j] & 1); /* the loops below count the cell itself */
            for (int a = imax(0, i - 1); a <= imin(m - 1, i + 1); a++) {
                for (int b = imax(0, j - 1); b <= imin(n - 1, j + 1); b++) live += board[a][b] & 1;
            }
            if (live == 3 || (live == 2 && (board[i][j] & 1))) {
                board[i][j] |= 2;
            }
        }
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) board[i][j] >>= 1;
    }
}
