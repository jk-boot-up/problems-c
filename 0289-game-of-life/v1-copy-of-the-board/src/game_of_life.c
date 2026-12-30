#include "game_of_life.h"

#include <stdlib.h>
#include <string.h>

#include "alloc.h"
#include "util.h"

void game_of_life(int m, int n, int board[m][n]) {
    int (*old)[n] = xmalloc((size_t)m * sizeof *old);
    memcpy(old, board, (size_t)m * sizeof *old);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            int live = -old[i][j]; /* the loops below count the cell itself */
            for (int a = imax(0, i - 1); a <= imin(m - 1, i + 1); a++) {
                for (int b = imax(0, j - 1); b <= imin(n - 1, j + 1); b++) live += old[a][b];
            }
            board[i][j] = live == 3 || (live == 2 && old[i][j]);
        }
    }
    free(old);
}
