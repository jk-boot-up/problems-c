//// h
/* Returns in how many ways n steps can be climbed, taking 1 or 2 at a time (n <= 45). */
int climb_stairs(int n);
//// v1
static int ways(int n, int *memo) {
    if (n <= 1) return 1;
    if (memo[n] == 0) memo[n] = ways(n - 1, memo) + ways(n - 2, memo);
    return memo[n];
}

int climb_stairs(int n) {
    int *memo = xcalloc((size_t)n + 1, sizeof *memo);
    int result = ways(n, memo);
    free(memo);
    return result;
}
//// v2
int climb_stairs(int n) {
    int a = 1, b = 1; /* ways to reach step i-2 and i-1 */
    for (int i = 2; i <= n; i++) {
        int c = a + b;
        a = b;
        b = c;
    }
    return b;
}
//// test
TEST(counts) {
    CHECK_INT(1, climb_stairs(1));
    CHECK_INT(2, climb_stairs(2));
    CHECK_INT(3, climb_stairs(3));
    CHECK_INT(8, climb_stairs(5));
    CHECK_INT(1836311903, climb_stairs(45));
}
