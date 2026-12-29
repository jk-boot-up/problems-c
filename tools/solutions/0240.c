//// h
/* Every row and every column of the matrix is sorted. Returns whether it contains target. */
bool search_matrix(int m, int n, int matrix[m][n], int target);
//// v1
bool search_matrix(int m, int n, int matrix[m][n], int target) {
    for (int r = 0; r < m && matrix[r][0] <= target; r++) {
        if (bsearch(&target, matrix[r], (size_t)n, sizeof(int), cmp_int)) return true;
    }
    return false;
}
//// v2
bool search_matrix(int m, int n, int matrix[m][n], int target) {
    int r = 0, c = n - 1;
    while (r < m && c >= 0) {
        int v = matrix[r][c];
        if (v == target) return true;
        if (v > target) c--; else r++;
    }
    return false;
}
//// test
TEST(searches) {
    int m[][5] = {{1, 4, 7, 11, 15}, {2, 5, 8, 12, 19}, {3, 6, 9, 16, 22}, {10, 13, 14, 17, 24}, {18, 21, 23, 26, 30}};
    CHECK(search_matrix(5, 5, m, 5));
    CHECK(!search_matrix(5, 5, m, 20));
    CHECK(search_matrix(5, 5, m, 30));
    CHECK(search_matrix(5, 5, m, 1));
    CHECK(!search_matrix(5, 5, m, 0));
}
