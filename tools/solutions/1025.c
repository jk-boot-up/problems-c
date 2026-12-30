//// h
/*
 * Two players take turns: choose x with 0 < x < n that divides n, and replace n by n - x. Who cannot move loses. Returns
 * whether the first player wins if both play best.
 */
bool divisor_game(int n);
//// v1
bool divisor_game(int n) {
    bool *wins = xcalloc((size_t)n + 1, sizeof *wins);
    for (int m = 2; m <= n; m++) {
        for (int x = 1; x < m && !wins[m]; x++) wins[m] = m % x == 0 && !wins[m - x];
    }
    bool result = wins[n];
    free(wins);
    return result;
}
//// v2
bool divisor_game(int n) { return n % 2 == 0; }
//// test
TEST(examples) {
    CHECK(divisor_game(2));
    CHECK(!divisor_game(3));
    CHECK(!divisor_game(1));
    CHECK(divisor_game(1000));
    CHECK(!divisor_game(999));
}
