//// h
/* Returns whether all numbers (>= 0) on each diagonal from the upper left to the lower right are equal. */
bool is_toeplitz_matrix(int m, int n, int matrix[m][n]);
//// v1
bool is_toeplitz_matrix(int m, int n, int matrix[m][n]) {
    int *value = xmalloc((size_t)(m + n - 1) * sizeof *value); /* first number of each diagonal, or -1 */
    for (int d = 0; d < m + n - 1; d++) value[d] = -1;
    bool equal = true;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            int d = r - c + n - 1;
            if (value[d] < 0) value[d] = matrix[r][c];
            equal &= value[d] == matrix[r][c];
        }
    }
    free(value);
    return equal;
}
//// v2
bool is_toeplitz_matrix(int m, int n, int matrix[m][n]) {
    for (int r = 1; r < m; r++) {
        for (int c = 1; c < n; c++) {
            if (matrix[r][c] != matrix[r - 1][c - 1]) return false;
        }
    }
    return true;
}
//// test
TEST(examples) {
    CHECK(is_toeplitz_matrix(GRID(4, {1, 2, 3, 4}, {5, 1, 2, 3}, {9, 5, 1, 2})));
    CHECK(!is_toeplitz_matrix(GRID(2, {1, 2}, {2, 2})));
    CHECK(is_toeplitz_matrix(GRID(1, {7})));
}
