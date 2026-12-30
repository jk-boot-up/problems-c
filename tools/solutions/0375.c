//// h
/*
 * A secret number is from 1 to n; each wrong guess costs its value and tells whether the secret is higher or lower. Returns
 * the smallest amount of money that is always enough.
 */
int get_money_amount(int n);
//// v1
static int cost(int lo, int hi) {
    if (lo >= hi) return 0;
    int best = INT_MAX;
    for (int x = lo; x < hi; x++) best = imin(best, x + imax(cost(lo, x - 1), cost(x + 1, hi)));
    return best;
}

int get_money_amount(int n) { return cost(1, n); }
//// v2
int get_money_amount(int n) {
    int (*cost)[n + 2] = xcalloc((size_t)n + 2, sizeof *cost); /* cost[lo][hi]: if the secret is from lo to hi */
    for (int lo = n - 1; lo > 0; lo--) {
        for (int hi = lo + 1; hi <= n; hi++) {
            cost[lo][hi] = INT_MAX;
            for (int x = lo; x < hi; x++) {
                cost[lo][hi] = imin(cost[lo][hi], x + imax(cost[lo][x - 1], cost[x + 1][hi]));
            }
        }
    }
    int result = cost[1][n];
    free(cost);
    return result;
}
//// test
TEST(examples) {
    CHECK_INT(16, get_money_amount(10));
    CHECK_INT(0, get_money_amount(1));
    CHECK_INT(1, get_money_amount(2));
    CHECK_INT(10, get_money_amount(7));
}
