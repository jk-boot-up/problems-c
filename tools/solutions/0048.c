//// h
/* Rotates the matrix by 90 degrees clockwise. */
void rotate(int n, int matrix[n][n]);
//// v1
void rotate(int n, int matrix[n][n]) {
    int (*rotated)[n] = xmalloc((size_t)n * sizeof *rotated);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            rotated[j][n - 1 - i] = matrix[i][j];
        }
    }
    memcpy(matrix, rotated, (size_t)n * sizeof *rotated);
    free(rotated);
}
//// v2
void rotate(int n, int matrix[n][n]) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            swap_int(&matrix[i][j], &matrix[j][i]);
        }
    }
    for (int i = 0; i < n; i++) {
        for (int l = 0, r = n - 1; l < r; l++, r--) {
            swap_int(&matrix[i][l], &matrix[i][r]);
        }
    }
}
//// test
TEST(three_by_three) {
    int m[][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    rotate(3, m);
    CHECK_GRID(m, 7, 4, 1, 8, 5, 2, 9, 6, 3);
}

TEST(four_by_four) {
    int m[][4] = {{5, 1, 9, 11}, {2, 4, 8, 10}, {13, 3, 6, 7}, {15, 14, 12, 16}};
    rotate(4, m);
    CHECK_GRID(m, 15, 13, 2, 5, 14, 3, 4, 1, 12, 6, 8, 9, 16, 7, 10, 11);
}

TEST(single) {
    int m[][1] = {{1}};
    rotate(1, m);
    CHECK_GRID(m, 1);
}
