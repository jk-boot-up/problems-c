//// h
/* Splits n (2 to 58) into at least two positive summands and returns the largest possible product of them. */
int integer_break(int n);
//// v1
int integer_break(int n) {
    int *best = xcalloc((size_t)n + 1, sizeof *best);
    best[1] = 1;
    for (int i = 2; i <= n; i++) {
        for (int j = 1; j < i; j++) best[i] = imax(best[i], j * imax(i - j, best[i - j]));
    }
    int result = best[n];
    free(best);
    return result;
}
//// v2
int integer_break(int n) {
    if (n <= 3) return n - 1;
    int product = 1;
    for (; n > 4; n -= 3) product *= 3;
    return product * n;
}
//// test
TEST(products) {
    int cases[][2] = {{2, 1}, {3, 2}, {4, 4}, {5, 6}, {6, 9}, {7, 12}, {8, 18}, {10, 36}, {58, 1549681956}};
    for (int i = 0; i < 9; i++) CHECK_INT(cases[i][1], integer_break(cases[i][0]));
}
