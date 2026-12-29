//// h
/*
 * One operation changes the signs of two neighbouring cells; it can be used any number of times. Returns the largest
 * possible sum of the matrix.
 */
long long max_matrix_sum(int m, int n, int matrix[m][n]);
//// v1
long long max_matrix_sum(int m, int n, int matrix[m][n]) {
    long long even = 0, odd = LLONG_MIN / 2; /* largest sums with an even and an odd number of changed signs */
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            int x = matrix[r][c];
            long long next_even = lmax(even + x, odd - x);
            odd = lmax(odd + x, even - x);
            even = next_even;
        }
    }
    return even;
}
//// v2
long long max_matrix_sum(int m, int n, int matrix[m][n]) {
    long long sum = 0;
    int smallest = INT_MAX, negative = 0;
    for (int r = 0; r < m; r++) {
        for (int c = 0; c < n; c++) {
            sum += abs(matrix[r][c]);
            smallest = imin(smallest, abs(matrix[r][c]));
            negative += matrix[r][c] < 0;
        }
    }
    return negative % 2 == 0 ? sum : sum - 2LL * smallest;
}
//// test
TEST(examples) {
    CHECK_INT(4, max_matrix_sum(GRID(2, {1, -1}, {-1, 1})));
    CHECK_INT(16, max_matrix_sum(GRID(3, {1, 2, 3}, {-1, -2, -3}, {1, 2, 3})));
    CHECK_INT(6, max_matrix_sum(GRID(2, {-1, 0}, {2, 3})));
}
