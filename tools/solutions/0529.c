//// h
/*
 * Changes the board after a click on (row, col). 'M' is a hidden mine and 'E' a hidden empty cell. A mine becomes 'X'; an
 * empty cell shows the number of mines around it, or becomes 'B' and also reveals its neighbours if there are none.
 */
void update_board(int m, int n, char board[m][n + 1], int row, int col);
//// v1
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
//// v2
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
//// test
static void check(const char *expected, int row, int col, int m, int n, char board[m][n + 1]) {
    char text[64] = "";
    update_board(m, n, board, row, col);
    for (int i = 0; i < m; i++) strcat(strcat(text, board[i]), "/");
    CHECK_STR(expected, text);
}

TEST(examples) {
    check("B1E1B/B1M1B/B111B/BBBBB/", 3, 0, CGRID(5, "EEEEE", "EEMEE", "EEEEE", "EEEEE"));
    check("B1E1B/B1X1B/B111B/BBBBB/", 1, 2, CGRID(5, "B1E1B", "B1M1B", "B111B", "BBBBB"));
    check("2M/ME/", 0, 0, CGRID(2, "EM", "ME"));
}
