//// h
/* Returns in how many ways the coins, each usable many times, add up to amount; the order does not matter. */
int change(int amount, const int *coins, int n);
//// v1
static int count(const int *coins, int n, int i, int left) {
    if (left == 0) return 1;
    if (left < 0 || i == n) return 0;
    return count(coins, n, i, left - coins[i]) + count(coins, n, i + 1, left);
}

int change(int amount, const int *coins, int n) {
    return count(coins, n, 0, amount);
}
//// v2
int change(int amount, const int *coins, int n) {
    /* Unsigned: counts that do not matter for the answer may overflow, which is only allowed for unsigned types. */
    unsigned *ways = xcalloc((size_t)amount + 1, sizeof *ways);
    ways[0] = 1;
    for (int i = 0; i < n; i++) {
        for (int a = coins[i]; a <= amount; a++) ways[a] += ways[a - coins[i]];
    }
    int result = (int)ways[amount];
    free(ways);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(4, change(5, INTS(1, 2, 5)));
    CHECK_INT(0, change(3, INTS(2)));
    CHECK_INT(1, change(10, INTS(10)));
    CHECK_INT(1, change(0, INTS(7)));
}
