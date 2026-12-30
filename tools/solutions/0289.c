//// h
/* Replaces the board (1 = live, 0 = dead) by its next generation. */
void game_of_life(int m, int n, int board[m][n]);
//// v1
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
//// v2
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
//// test
TEST(glider) {
    int b[][3] = {{0, 1, 0}, {0, 0, 1}, {1, 1, 1}, {0, 0, 0}};
    game_of_life(4, 3, b);
    CHECK_GRID(b, 0, 0, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0);
}

TEST(block) {
    int b[][2] = {{1, 1}, {1, 0}};
    game_of_life(2, 2, b);
    CHECK_GRID(b, 1, 1, 1, 1);
}

TEST(blinker) {
    int b[][3] = {{0, 0, 0}, {1, 1, 1}, {0, 0, 0}};
    game_of_life(3, 3, b);
    CHECK_GRID(b, 0, 1, 0, 0, 1, 0, 0, 1, 0);
}
