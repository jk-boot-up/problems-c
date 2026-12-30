//// h
/* Returns the fewest coins that add up to amount, each coin usable many times, or -1. */
int coin_change(const int *coins, int n, int amount);
//// v1
#define UNKNOWN (-2)

static int solve(const int *coins, int n, int a, int *memo) {
    if (a == 0) return 0;
    if (memo[a] != UNKNOWN) return memo[a];
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        if (coins[i] > a) continue;
        int sub = solve(coins, n, a - coins[i], memo);
        if (sub >= 0) best = imin(best, sub + 1);
    }
    return memo[a] = best == INT_MAX ? -1 : best;
}

int coin_change(const int *coins, int n, int amount) {
    int *memo = xmalloc((size_t)(amount + 1) * sizeof *memo);
    for (int a = 0; a <= amount; a++) memo[a] = UNKNOWN;
    int result = solve(coins, n, amount, memo);
    free(memo);
    return result;
}
//// v2
int coin_change(const int *coins, int n, int amount) {
    int *dp = xmalloc((size_t)(amount + 1) * sizeof *dp);
    dp[0] = 0;
    for (int a = 1; a <= amount; a++) {
        dp[a] = amount + 1; /* impossible so far */
        for (int i = 0; i < n; i++) {
            if (coins[i] <= a) dp[a] = imin(dp[a], dp[a - coins[i]] + 1);
        }
    }
    int result = dp[amount] > amount ? -1 : dp[amount];
    free(dp);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(3, coin_change(INTS(1, 2, 5), 11));
    CHECK_INT(-1, coin_change(INTS(2), 3));
    CHECK_INT(0, coin_change(INTS(1), 0));
}

TEST(greedy_fails) {
    CHECK_INT(2, coin_change(INTS(1, 3, 4), 6));
}

TEST(huge_coin) {
    CHECK_INT(1, coin_change(INTS(2147483647, 1), 1));
}
