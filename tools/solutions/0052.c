//// h
/* Returns in how many ways n queens fit on an n x n board without attacking each other. */
int total_n_queens(int n);
//// v1
typedef struct {
    int n;
    bool *col, *d1, *d2; /* occupied columns and diagonals */
} Board;

static int place(Board *b, int r) {
    if (r == b->n) return 1;
    int count = 0;
    for (int c = 0; c < b->n; c++) {
        bool *col = &b->col[c], *d1 = &b->d1[r + c], *d2 = &b->d2[r - c + b->n - 1];
        if (*col || *d1 || *d2) continue;
        *col = *d1 = *d2 = true;
        count += place(b, r + 1);
        *col = *d1 = *d2 = false;
    }
    return count;
}

int total_n_queens(int n) {
    bool *flags = xcalloc((size_t)(5 * n), sizeof *flags);
    Board b = {n, flags, flags + n, flags + 3 * n};
    int count = place(&b, 0);
    free(flags);
    return count;
}
//// v2
static int place(int n, int row, unsigned cols, unsigned diag1, unsigned diag2) {
    if (row == n) return 1;
    int count = 0;
    unsigned open = ~(cols | diag1 | diag2) & ((1u << n) - 1);
    while (open) {
        unsigned bit = open & (~open + 1); /* lowest free column */
        open -= bit;
        count += place(n, row + 1, cols | bit, (diag1 | bit) << 1, (diag2 | bit) >> 1);
    }
    return count;
}

int total_n_queens(int n) {
    return place(n, 0, 0, 0, 0);
}
//// test
TEST(counts) {
    CHECK_INT(1, total_n_queens(1));
    CHECK_INT(0, total_n_queens(2));
    CHECK_INT(0, total_n_queens(3));
    CHECK_INT(2, total_n_queens(4));
    CHECK_INT(10, total_n_queens(5));
    CHECK_INT(92, total_n_queens(8));
    CHECK_INT(352, total_n_queens(9));
}
