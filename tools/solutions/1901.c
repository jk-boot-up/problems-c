//// h
/*
 * Writes row and column of a cell to out that is larger than all its neighbours up, down, left and right. Neighbours are
 * never equal.
 */
void find_peak_grid(int m, int n, int mat[m][n], int out[2]);
//// v1
void find_peak_grid(int m, int n, int mat[m][n], int out[2]) {
    int r = 0, c = 0;
    while (true) {
        int x = mat[r][c];
        if (r > 0 && mat[r - 1][c] > x) r--;
        else if (r + 1 < m && mat[r + 1][c] > x) r++;
        else if (c > 0 && mat[r][c - 1] > x) c--;
        else if (c + 1 < n && mat[r][c + 1] > x) c++;
        else break;
    }
    out[0] = r;
    out[1] = c;
}
//// v2
void find_peak_grid(int m, int n, int mat[m][n], int out[2]) {
    int lo = 0, hi = n - 1;
    while (true) {
        int c = lo + (hi - lo) / 2, r = 0; /* r: row of the largest number in column c */
        for (int i = 1; i < m; i++) {
            if (mat[i][c] > mat[r][c]) r = i;
        }
        if (c > lo && mat[r][c - 1] > mat[r][c]) {
            hi = c - 1;
        } else if (c < hi && mat[r][c + 1] > mat[r][c]) {
            lo = c + 1;
        } else {
            out[0] = r;
            out[1] = c;
            return;
        }
    }
}
//// test
static void check(int m, int n, int mat[m][n]) {
    int p[2];
    find_peak_grid(m, n, mat, p);
    int r = p[0], c = p[1], x = mat[r][c];
    CHECK(r == 0 || mat[r - 1][c] < x);
    CHECK(c == 0 || mat[r][c - 1] < x);
    CHECK(r == m - 1 || mat[r + 1][c] < x);
    CHECK(c == n - 1 || mat[r][c + 1] < x);
}

TEST(examples) {
    check(GRID(2, {1, 4}, {3, 2}));
    check(GRID(3, {10, 20, 15}, {21, 30, 14}, {7, 16, 32}));
    check(GRID(1, {5}));
    check(GRID(5, {1, 2, 3, 4, 5}, {2, 3, 4, 5, 6}));
    check(GRID(4, {9, 1, 2, 3}, {8, 7, 6, 4}, {1, 2, 5, 3}));
}
