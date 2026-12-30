//// h
/* Returns the fewest square numbers that add up to n. */
int num_squares(int n);
//// v1
int num_squares(int n) {
    int best = n; /* n times 1 */
    for (int s = 1; s * s <= n; s++) best = imin(best, 1 + num_squares(n - s * s));
    return best;
}
//// v2
int num_squares(int n) {
    int *dp = xcalloc((size_t)n + 1, sizeof *dp);
    for (int i = 1; i <= n; i++) {
        dp[i] = i;
        for (int j = 1; j * j <= i; j++) dp[i] = imin(dp[i], dp[i - j * j] + 1);
    }
    int result = dp[n];
    free(dp);
    return result;
}
//// v3
static bool is_square(int x) {
    int root = (int)sqrt(x);
    return root * root == x;
}

int num_squares(int n) {
    if (is_square(n)) return 1;
    int rest = n;
    while (rest % 4 == 0) rest /= 4;
    if (rest % 8 == 7) return 4;
    for (int s = 1; s * s <= n; s++) {
        if (is_square(n - s * s)) return 2;
    }
    return 3;
}
//// test
TEST(counts) {
    CHECK_INT(3, num_squares(12));
    CHECK_INT(2, num_squares(13));
    CHECK_INT(1, num_squares(1));
    CHECK_INT(1, num_squares(16));
    CHECK_INT(4, num_squares(7));
}
