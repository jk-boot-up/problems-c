//// h
/* Returns in how many ways n candies can be given to three children if none gets more than limit. */
long long distribute_candies(int n, int limit);
//// v1
long long distribute_candies(int n, int limit) {
    long long total = 0;
    for (int first = 0; first <= imin(n, limit); first++) {
        int rest = n - first;
        total += imax(0, imin(rest, limit) - imax(0, rest - limit) + 1);
    }
    return total;
}
//// v2
/* Returns the number of ways without a limit. */
static long long ways(long long candies) { return candies < 0 ? 0 : (candies + 2) * (candies + 1) / 2; }

long long distribute_candies(int n, int limit) {
    long long over = limit + 1LL;
    return ways(n) - 3 * ways(n - over) + 3 * ways(n - 2 * over) - ways(n - 3 * over);
}
//// test
TEST(examples) {
    CHECK_INT(3, distribute_candies(5, 2));
    CHECK_INT(10, distribute_candies(3, 3));
    CHECK_INT(0, distribute_candies(7, 2));
    CHECK_INT(500001500001, distribute_candies(1000000, 1000000));
}
