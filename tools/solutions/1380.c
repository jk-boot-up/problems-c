//// h
/*
 * All numbers are different. Returns those that are the smallest of their row and the largest of their column. The caller
 * frees them.
 */
Vec lucky_numbers(int m, int n, int matrix[m][n]);
//// v1
static bool is_lucky(int m, int n, int matrix[m][n], int r, int c) {
    for (int i = 0; i < n; i++) {
        if (matrix[r][i] < matrix[r][c]) return false;
    }
    for (int i = 0; i < m; i++) {
        if (matrix[i][c] > matrix[r][c]) return false;
    }
    return true;
}

Vec lucky_numbers(int m, int n, int matrix[m][n]) {
    Vec lucky = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (is_lucky(m, n, matrix, r, c)) vec_push(&lucky, matrix[r][c]);
        }
    }
    return lucky;
}
//// v2
Vec lucky_numbers(int m, int n, int matrix[m][n]) {
    int *row_min = xmalloc((size_t)m * sizeof *row_min), *col_max = xmalloc((size_t)n * sizeof *col_max);
    for (int r = 0; r < m; r++) row_min[r] = INT_MAX;
    for (int c = 0; c < n; c++) col_max[c] = INT_MIN;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            row_min[r] = imin(row_min[r], matrix[r][c]);
            col_max[c] = imax(col_max[c], matrix[r][c]);
        }
    }
    Vec lucky = {0};
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (row_min[r] == col_max[c]) vec_push(&lucky, row_min[r]);
        }
    }
    free(row_min);
    free(col_max);
    return lucky;
}
//// test
TEST(examples) {
    CHECK_VEC("[15]", lucky_numbers(GRID(3, {3, 7, 8}, {9, 11, 13}, {15, 16, 17})));
    CHECK_VEC("[12]", lucky_numbers(GRID(4, {1, 10, 4, 2}, {9, 3, 8, 7}, {15, 16, 17, 12})));
    CHECK_VEC("[7]", lucky_numbers(GRID(2, {7, 8}, {1, 2})));
    CHECK_VEC("[]", lucky_numbers(GRID(2, {1, 4}, {3, 2})));
}
