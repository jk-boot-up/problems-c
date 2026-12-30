//// h
/*
 * Writes the numbers of the m x n matrix row by row into the r x c matrix out. Returns false and writes nothing if the
 * number of cells differs; the original matrix is the answer then.
 */
bool matrix_reshape(int m, int n, int mat[m][n], int r, int c, int out[r][c]);
//// v1
bool matrix_reshape(int m, int n, int mat[m][n], int r, int c, int out[r][c]) {
    if (m * n != r * c) return false;
    size_t row = (size_t)n * sizeof(int), out_row = (size_t)c * sizeof(int);
    int *flat = xmalloc((size_t)m * row);
    for (int i = 0; i < m; i++) memcpy(flat + i * n, mat[i], row);
    for (int i = 0; i < r; i++) memcpy(out[i], flat + i * c, out_row);
    free(flat);
    return true;
}
//// v2
bool matrix_reshape(int m, int n, int mat[m][n], int r, int c, int out[r][c]) {
    if (m * n != r * c) return false;
    for (int k = 0; k < m * n; k++) out[k / c][k % c] = mat[k / n][k % n];
    return true;
}
//// test
TEST(examples) {
    int mat[2][2] = {{1, 2}, {3, 4}}, row[1][4], column[4][1], large[2][4];
    CHECK(matrix_reshape(2, 2, mat, 1, 4, row));
    CHECK_GRID(row, 1, 2, 3, 4);
    CHECK(!matrix_reshape(2, 2, mat, 2, 4, large));
    CHECK(matrix_reshape(2, 2, mat, 4, 1, column));
    CHECK_GRID(column, 1, 2, 3, 4);
}
