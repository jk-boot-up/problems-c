//// h
/* The matrix is sorted when it is read row by row. Returns whether it contains target. */
bool search_matrix(int m, int n, int matrix[m][n], int target);
//// v1
bool search_matrix(int m, int n, int matrix[m][n], int target) {
    int r = 0, c = n - 1;
    while (r < m && c >= 0) {
        if (matrix[r][c] == target) return true;
        if (matrix[r][c] > target) c--;
        else r++;
    }
    return false;
}
//// v2
bool search_matrix(int m, int n, int matrix[m][n], int target) {
    int lo = 0, hi = m * n - 1;
    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2, v = matrix[mid / n][mid % n];
        if (v == target) return true;
        if (v < target) lo = mid + 1; else hi = mid - 1;
    }
    return false;
}
//// test
TEST(searches) {
    int matrix[][4] = {{1, 3, 5, 7}, {10, 11, 16, 20}, {23, 30, 34, 60}};
    CHECK(search_matrix(3, 4, matrix, 3));
    CHECK(!search_matrix(3, 4, matrix, 13));
    CHECK(search_matrix(3, 4, matrix, 1));
    CHECK(search_matrix(3, 4, matrix, 60));
    CHECK(!search_matrix(3, 4, matrix, 0));
    CHECK(!search_matrix(3, 4, matrix, 61));
}
