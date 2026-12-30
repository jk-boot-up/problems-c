//// h
/* Returns the m * n values of the matrix in spiral order. The caller frees the array. */
int *spiral_order(int m, int n, int matrix[m][n]);
//// v1
int *spiral_order(int m, int n, int matrix[m][n]) {
    int r = 0, c = 0, dr = 0, dc = 1;
    bool *seen = xcalloc((size_t)(m * n), sizeof *seen);
    int *out = xmalloc((size_t)(m * n) * sizeof *out);
    for (int i = 0; i < m * n; i++) {
        out[i] = matrix[r][c];
        seen[r * n + c] = true;
        int a = r + dr, b = c + dc;
        if (a < 0 || b < 0 || a == m || b == n || seen[a * n + b]) { /* turn right */
            int t = dr;
            dr = dc;
            dc = -t;
        }
        r += dr;
        c += dc;
    }
    free(seen);
    return out;
}
//// v2
int *spiral_order(int m, int n, int matrix[m][n]) {
    int *out = xmalloc((size_t)(m * n) * sizeof *out), k = 0;
    int top = 0, bottom = m - 1, left = 0, right = n - 1;
    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; c++) out[k++] = matrix[top][c];
        top++;
        for (int r = top; r <= bottom; r++) out[k++] = matrix[r][right];
        right--;
        if (top <= bottom) {
            for (int c = right; c >= left; c--) out[k++] = matrix[bottom][c];
            bottom--;
        }
        if (left <= right) {
            for (int r = bottom; r >= top; r--) out[k++] = matrix[r][left];
            left++;
        }
    }
    return out;
}
//// test
TEST(square) {
    int *out = spiral_order(GRID(3, {1, 2, 3}, {4, 5, 6}, {7, 8, 9}));
    CHECK_ARR(out, 9, 1, 2, 3, 6, 9, 8, 7, 4, 5);
    free(out);
}

TEST(wide) {
    int *out = spiral_order(GRID(4, {1, 2, 3, 4}, {5, 6, 7, 8}, {9, 10, 11, 12}));
    CHECK_ARR(out, 12, 1, 2, 3, 4, 8, 12, 11, 10, 9, 5, 6, 7);
    free(out);
}

TEST(single_column) {
    int *out = spiral_order(GRID(1, {1}, {2}, {3}));
    CHECK_ARR(out, 3, 1, 2, 3);
    free(out);
}
