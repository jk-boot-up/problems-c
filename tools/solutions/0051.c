//// h
/*
 * Returns every way to put n queens on an n x n board without attacks. A board is one string: n rows of '.' and 'Q',
 * separated by '\n'. The caller frees the boards.
 */
StrVec solve_n_queens(int n);
//// v1
static bool peaceful(const int *column, int n) {
    for (int a = 0; a < n; a++) {
        for (int b = a + 1; b < n; b++) {
            if (b - a == abs(column[a] - column[b])) return false;
        }
    }
    return true;
}

static char *board(const int *column, int n) {
    StrBuf text = {0};
    for (int r = 0; r < n; r++) {
        if (r > 0) sb_char(&text, '\n');
        for (int c = 0; c < n; c++) sb_char(&text, c == column[r] ? 'Q' : '.');
    }
    return sb_take(&text);
}

static void place(int n, int row, int *column, bool *used, StrVec *out) {
    if (row == n) {
        if (peaceful(column, n)) strvec_push(out, board(column, n));
        return;
    }
    for (int c = 0; c < n; c++) {
        if (used[c]) continue;
        used[c] = true;
        column[row] = c;
        place(n, row + 1, column, used, out);
        used[c] = false;
    }
}

StrVec solve_n_queens(int n) {
    StrVec out = {0};
    int *column = xmalloc((size_t)n * sizeof *column);
    bool *used = xcalloc((size_t)n, sizeof *used);
    place(n, 0, column, used, &out);
    free(column);
    free(used);
    return out;
}
//// v2
typedef struct {
    int n;
    int *queens;          /* the column of the queen in each row */
    bool *col, *d1, *d2;  /* occupied columns and diagonals */
} Search;

static char *board(const int *queens, int n) {
    StrBuf text = {0};
    for (int r = 0; r < n; r++) {
        if (r > 0) sb_char(&text, '\n');
        for (int c = 0; c < n; c++) sb_char(&text, c == queens[r] ? 'Q' : '.');
    }
    return sb_take(&text);
}

static void place(Search *s, int r, StrVec *out) {
    if (r == s->n) {
        strvec_push(out, board(s->queens, s->n));
        return;
    }
    for (int c = 0; c < s->n; c++) {
        bool *col = &s->col[c], *d1 = &s->d1[r + c], *d2 = &s->d2[r - c + s->n - 1];
        if (*col || *d1 || *d2) continue;
        s->queens[r] = c;
        *col = *d1 = *d2 = true;
        place(s, r + 1, out);
        *col = *d1 = *d2 = false;
    }
}

StrVec solve_n_queens(int n) {
    StrVec out = {0};
    int *queens = xmalloc((size_t)n * sizeof *queens);
    bool *flags = xcalloc((size_t)(5 * n), sizeof *flags);
    Search s = {n, queens, flags, flags + n, flags + 3 * n};
    place(&s, 0, &out);
    free(queens);
    free(flags);
    return out;
}
//// test
TEST(four) {
    CHECK_STRVEC("[.Q..\n...Q\nQ...\n..Q.,..Q.\nQ...\n...Q\n.Q..]", solve_n_queens(4));
}

TEST(counts) {
    StrVec one = solve_n_queens(1), eight = solve_n_queens(8);
    CHECK_INT(1, one.len);
    CHECK_INT(92, eight.len);
    strvec_free(&one);
    strvec_free(&eight);
}
