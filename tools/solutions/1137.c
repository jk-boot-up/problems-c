//// h
/* Returns T(n), where T(0) = 0, T(1) = T(2) = 1 and every later number is the sum of the three before it (n <= 37). */
int tribonacci(int n);
//// v1
static int value(int n, int *memo) {
    if (n < 2) return n;
    if (n == 2) return 1;
    if (memo[n] == 0) memo[n] = value(n - 1, memo) + value(n - 2, memo) + value(n - 3, memo);
    return memo[n];
}

int tribonacci(int n) {
    int *memo = xcalloc((size_t)n + 1, sizeof *memo);
    int result = value(n, memo);
    free(memo);
    return result;
}
//// v2
int tribonacci(int n) {
    if (n == 0) return 0;
    int a = 0, b = 1, c = 1;
    for (int i = 3; i <= n; i++) {
        int d = a + b + c;
        a = b;
        b = c;
        c = d;
    }
    return c;
}
//// test
TEST(values) {
    CHECK_INT(0, tribonacci(0));
    CHECK_INT(1, tribonacci(1));
    CHECK_INT(1, tribonacci(2));
    CHECK_INT(4, tribonacci(4));
    CHECK_INT(1389537, tribonacci(25));
    CHECK_INT(2082876103, tribonacci(37));
}
