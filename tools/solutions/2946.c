//// h
/*
 * In each of k steps, the rows with an even index are shifted by one to the left and the others to the right, cyclically.
 * Returns whether the matrix is the same in the end.
 */
bool are_similar(int m, int n, int mat[m][n], int k);
//// v1
bool are_similar(int m, int n, int mat[m][n], int k) {
    int *row = xmalloc((size_t)n * sizeof *row);
    size_t size = (size_t)n * sizeof *row, moved = size - sizeof *row; /* bytes of the row, and without one number */
    bool similar = true;
    for (int r = 0; r < m && similar; r++) {
        memcpy(row, mat[r], size);
        for (int step = 0; step < k; step++) {
            if (r % 2 == 0) {
                int first = row[0];
                memmove(row, row + 1, moved);
                row[n - 1] = first;
            } else {
                int last = row[n - 1];
                memmove(row + 1, row, moved);
                row[0] = last;
            }
        }
        similar = memcmp(row, mat[r], size) == 0;
    }
    free(row);
    return similar;
}
//// v2
bool are_similar(int m, int n, int mat[m][n], int k) {
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            if (mat[r][c] != mat[r][(c + k) % n]) return false;
        }
    }
    return true;
}
//// test
TEST(examples) {
    int a[][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, b[][4] = {{1, 2, 1, 2}, {5, 5, 5, 5}, {6, 3, 6, 3}};
    int c[][2] = {{2, 2}, {2, 2}}, d[][3] = {{1, 2, 3}};
    CHECK(!are_similar(3, 3, a, 4));
    CHECK(are_similar(3, 4, b, 2));
    CHECK(are_similar(2, 2, c, 3));
    CHECK(are_similar(1, 3, d, 3));
}
