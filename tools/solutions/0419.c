//// h
/* Ships are straight lines of 'X' that never touch each other; '.' is water. Returns the number of ships. */
int count_battleships(int m, int n, char board[m][n + 1]);
//// v1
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
//// v2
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
//// test
TEST(examples) {
    CHECK_INT(2, count_battleships(CGRID(4, "X..X", "...X", "...X")));
    CHECK_INT(0, count_battleships(CGRID(1, ".")));
    CHECK_INT(3, count_battleships(CGRID(4, "XX.X", "...X", "X...")));
}
