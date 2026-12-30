//// h
/* Returns in how many ways n dice with k faces can show the sum target, modulo 1,000,000,007. */
int num_rolls_to_target(int n, int k, int target);
//// v1
#define MOD 1000000007

static int count(int k, int target, int dice, int rest, int memo[][target + 1]) {
    if (rest < 0) return 0;
    if (dice == 0) return rest == 0;
    if (memo[dice][rest] >= 0) return memo[dice][rest];
    int ways = 0;
    for (int face = 1; face <= k; face++) ways = (ways + count(k, target, dice - 1, rest - face, memo)) % MOD;
    return memo[dice][rest] = ways;
}

int num_rolls_to_target(int n, int k, int target) {
    int (*memo)[target + 1] = xmalloc((size_t)(n + 1) * sizeof *memo);
    for (int d = 0; d <= n; d++) {
        for (int s = 0; s <= target; s++) memo[d][s] = -1; /* not computed yet */
    }
    int result = count(k, target, n, target, memo);
    free(memo);
    return result;
}
//// v2
#define MOD 1000000007

int num_rolls_to_target(int n, int k, int target) {
    int *ways = xcalloc((size_t)target + 1, sizeof *ways); /* ways[s] for the dice so far */
    ways[0] = 1;
    for (int d = 1; d <= n; d++) {
        int *next = xcalloc((size_t)target + 1, sizeof *next);
        for (int s = 1; s <= target; s++) {
            for (int face = 1; face <= k && face <= s; face++) next[s] = (next[s] + ways[s - face]) % MOD;
        }
        free(ways);
        ways = next;
    }
    int result = ways[target];
    free(ways);
    return result;
}
//// sub
A value of `NULL` means => A value of -1 means
//// test
TEST(ways) {
    CHECK_INT(1, num_rolls_to_target(1, 6, 3));
    CHECK_INT(6, num_rolls_to_target(2, 6, 7));
    CHECK_INT(222616187, num_rolls_to_target(30, 30, 500));
    CHECK_INT(0, num_rolls_to_target(2, 6, 13));
    CHECK_INT(3, num_rolls_to_target(3, 2, 4));
}
