//// h
/* Turns every 'O' that is not connected to the border into 'X'. The rows are strings. */
void solve(int m, int n, char board[m][n + 1]);
//// v1
static const int DIRS[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

void solve(int m, int n, char board[m][n + 1]) {
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *region = xmalloc((size_t)(m * n) * sizeof *region); /* cell (r, c) is stored as r * n + c */
    for (int start = 0; start < m * n; start++) {
        if (board[start / n][start % n] != 'O' || seen[start]) continue;
        int size = 0;
        bool border = false;
        region[size++] = start;
        seen[start] = true;
        for (int i = 0; i < size; i++) { /* the region grows while we walk over it */
            int r = region[i] / n, c = region[i] % n;
            if (r == 0 || c == 0 || r == m - 1 || c == n - 1) border = true;
            for (int d = 0; d < 4; d++) {
                int a = r + DIRS[d][0], b = c + DIRS[d][1];
                if (a < 0 || b < 0 || a == m || b == n || board[a][b] != 'O' || seen[a * n + b]) continue;
                seen[a * n + b] = true;
                region[size++] = a * n + b;
            }
        }
        for (int i = 0; i < size && !border; i++) board[region[i] / n][region[i] % n] = 'X';
    }
    free(seen);
    free(region);
}
//// v2
static const int DIRS[4][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}};

void solve(int m, int n, char board[m][n + 1]) {
    int *stack = xmalloc((size_t)(m * n) * sizeof *stack), top = 0; /* cell (r, c) is stored as r * n + c */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if ((r == 0 || c == 0 || r == m - 1 || c == n - 1) && board[r][c] == 'O') {
                board[r][c] = '#'; /* safe */
                stack[top++] = r * n + c;
            }
        }
    }
    while (top > 0) {
        int cell = stack[--top];
        for (int d = 0; d < 4; d++) {
            int r = cell / n + DIRS[d][0], c = cell % n + DIRS[d][1];
            if (r >= 0 && r < m && c >= 0 && c < n && board[r][c] == 'O') {
                board[r][c] = '#';
                stack[top++] = r * n + c;
            }
        }
    }
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) board[r][c] = board[r][c] == '#' ? 'O' : 'X';
    }
    free(stack);
}
//// test
TEST(example) {
    char b[][5] = {"XXXX", "XOOX", "XXOX", "XOXX"};
    solve(4, 4, b);
    CHECK_STR("XXXX", b[0]);
    CHECK_STR("XXXX", b[1]);
    CHECK_STR("XXXX", b[2]);
    CHECK_STR("XOXX", b[3]);
}

TEST(border_connected) {
    char b[][4] = {"OOO", "OXO", "OOO"};
    solve(3, 3, b);
    CHECK_STR("OOO", b[0]);
    CHECK_STR("OXO", b[1]);
    CHECK_STR("OOO", b[2]);
}

TEST(single) {
    char b[][2] = {"X"};
    solve(1, 1, b);
    CHECK_STR("X", b[0]);
}
