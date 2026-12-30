//// h
/* Sets the whole row and column of every 0 in the matrix to 0. */
void set_zeroes(int m, int n, int matrix[m][n]);
//// v1
void set_zeroes(int m, int n, int matrix[m][n]) {
    bool *zero_row = xcalloc((size_t)m, sizeof *zero_row), *zero_col = xcalloc((size_t)n, sizeof *zero_col);
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (matrix[i][j] == 0) zero_row[i] = zero_col[j] = true;
        }
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (zero_row[i] || zero_col[j]) matrix[i][j] = 0;
        }
    }
    free(zero_row);
    free(zero_col);
}
//// v2
void set_zeroes(int m, int n, int matrix[m][n]) {
    bool first_row = false, first_col = false;
    for (int j = 0; j < n; j++) if (matrix[0][j] == 0) first_row = true;
    for (int i = 0; i < m; i++) if (matrix[i][0] == 0) first_col = true;
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (matrix[i][j] == 0) matrix[i][0] = matrix[0][j] = 0;
        }
    }
    for (int i = 1; i < m; i++) {
        for (int j = 1; j < n; j++) {
            if (matrix[i][0] == 0 || matrix[0][j] == 0) matrix[i][j] = 0;
        }
    }
    if (first_row) for (int j = 0; j < n; j++) matrix[0][j] = 0;
    if (first_col) for (int i = 0; i < m; i++) matrix[i][0] = 0;
}
//// test
TEST(centre_zero) {
    int m[][3] = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    set_zeroes(3, 3, m);
    CHECK_GRID(m, 1, 0, 1, 0, 0, 0, 1, 0, 1);
}

TEST(zeros_in_first_row) {
    int m[][4] = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    set_zeroes(3, 4, m);
    CHECK_GRID(m, 0, 0, 0, 0, 0, 4, 5, 0, 0, 3, 1, 0);
}

TEST(zero_in_first_column_only) {
    int m[][2] = {{1, 2}, {0, 3}};
    set_zeroes(2, 2, m);
    CHECK_GRID(m, 0, 2, 0, 0);
}
