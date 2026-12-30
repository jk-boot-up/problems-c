//// h
/*
 * Goes along the diagonals of the matrix, the first one to the upper right, the next one to the lower left, and so on.
 * Writes all m * n numbers in this order to out.
 */
void find_diagonal_order(int m, int n, int mat[m][n], int *out);
//// v1
void find_diagonal_order(int m, int n, int mat[m][n], int *out) {
    Vec *diagonals = xcalloc((size_t)(m + n - 1), sizeof *diagonals);
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) vec_push(&diagonals[r + c], mat[r][c]);
    }
    for (int d = 0; d < m + n - 1; d++) {
        int size = diagonals[d].len;
        for (int i = 0; i < size; i++) *out++ = diagonals[d].data[d % 2 == 0 ? size - 1 - i : i];
        vec_free(&diagonals[d]);
    }
    free(diagonals);
}
//// v2
void find_diagonal_order(int m, int n, int mat[m][n], int *out) {
    for (int d = 0; d < m + n - 1; d++) {
        bool up = d % 2 == 0;
        int r = up ? imin(d, m - 1) : imax(0, d - n + 1);
        for (int c = d - r; r >= 0 && c >= 0 && r < m && c < n; c = d - r) {
            *out++ = mat[r][c];
            r += up ? -1 : 1;
        }
    }
}
//// test
TEST(examples) {
    int out[9];
    find_diagonal_order(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9}), out);
    CHECK_ARR(out, 9, 1, 2, 4, 7, 5, 3, 6, 8, 9);
    find_diagonal_order(GRID(2, {1, 2}, {3, 4}), out);
    CHECK_ARR(out, 4, 1, 2, 3, 4);
    find_diagonal_order(GRID(3, {1, 2, 3}), out);
    CHECK_ARR(out, 3, 1, 2, 3);
    find_diagonal_order(GRID(1, {1}, {2}, {3}), out);
    CHECK_ARR(out, 3, 1, 2, 3);
}
