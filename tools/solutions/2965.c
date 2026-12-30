//// h
/*
 * The grid holds the numbers from 1 to n * n, but one of them twice and another one not at all. Writes the repeated and the
 * missing number to out.
 */
void find_missing_and_repeated_values(int n, int grid[n][n], int out[2]);
//// v1
void find_missing_and_repeated_values(int n, int grid[n][n], int out[2]) {
    int *count = xcalloc((size_t)(n * n) + 1, sizeof *count);
    for (int i = 0; i < n * n; i++) count[grid[i / n][i % n]]++;
    for (int x = 1; x <= n * n; x++) {
        if (count[x] == 2) out[0] = x;
        if (count[x] == 0) out[1] = x;
    }
    free(count);
}
//// v2
void find_missing_and_repeated_values(int n, int grid[n][n], int out[2]) {
    long long d = 0, q = 0; /* repeated - missing, and the difference of their squares */
    for (int i = 0; i < n * n; i++) {
        long long x = grid[i / n][i % n], expected = i + 1;
        d += x - expected;
        q += x * x - expected * expected;
    }
    long long sum = q / d;
    out[0] = (int)((sum + d) / 2);
    out[1] = (int)((sum - d) / 2);
}
//// test
TEST(examples) {
    int out[2], a[][2] = {{1, 3}, {2, 2}}, b[][3] = {{9, 1, 7}, {8, 9, 2}, {3, 4, 6}}, c[][2] = {{1, 1}, {2, 3}};
    find_missing_and_repeated_values(2, a, out);
    CHECK_ARR(out, 2, 2, 4);
    find_missing_and_repeated_values(3, b, out);
    CHECK_ARR(out, 2, 9, 5);
    find_missing_and_repeated_values(2, c, out);
    CHECK_ARR(out, 2, 1, 4);
}
