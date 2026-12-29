//// h
/* Returns the sum of the numbers on both diagonals; the middle of an odd matrix counts once. */
int diagonal_sum(int n, int mat[n][n]);
//// v1
int diagonal_sum(int n, int mat[n][n]) {
    int sum = 0;
    for (int r = 0; r < n; r++) {
        for (int c = 0; c < n; c++) {
            if (r == c || r + c == n - 1) sum += mat[r][c];
        }
    }
    return sum;
}
//// v2
int diagonal_sum(int n, int mat[n][n]) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += mat[i][i];
        if (i != n - 1 - i) sum += mat[i][n - 1 - i];
    }
    return sum;
}
//// test
TEST(examples) {
    int one[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, single[1][1] = {{5}};
    int ones[4][4] = {{1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}};
    CHECK_INT(25, diagonal_sum(3, one));
    CHECK_INT(8, diagonal_sum(4, ones));
    CHECK_INT(5, diagonal_sum(1, single));
}
