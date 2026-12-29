//// h
/*
 * Alice and Bob take turns to take 1, 2 or 3 stones from the front, and both play best. Returns who gets the larger sum,
 * "Alice" or "Bob", or "Tie".
 */
const char *stone_game_iii(const int *stone_value, int n);
//// v1
/* Returns the best lead of the player whose turn it is with these n stones. */
static int lead(const int *stones, int n) {
    if (n == 0) return 0;
    int best = INT_MIN, taken = 0;
    for (int k = 1; k <= imin(3, n); k++) {
        taken += stones[k - 1];
        best = imax(best, taken - lead(stones + k, n - k));
    }
    return best;
}

const char *stone_game_iii(const int *stone_value, int n) {
    int alice = lead(stone_value, n);
    return alice > 0 ? "Alice" : alice < 0 ? "Bob" : "Tie";
}
//// v2
const char *stone_game_iii(const int *stone_value, int n) {
    int lead[4] = {0}; /* lead[j % 4] for the next three positions */
    for (int i = n - 1; i >= 0; i--) {
        int best = INT_MIN, taken = 0;
        for (int j = i; j < imin(i + 3, n); j++) {
            taken += stone_value[j];
            int rest = j + 1 == n ? 0 : lead[(j + 1) % 4];
            best = imax(best, taken - rest);
        }
        lead[i % 4] = best;
    }
    return lead[0] > 0 ? "Alice" : lead[0] < 0 ? "Bob" : "Tie";
}
//// test
TEST(examples) {
    CHECK_STR("Bob", stone_game_iii(INTS(1, 2, 3, 7)));
    CHECK_STR("Alice", stone_game_iii(INTS(1, 2, 3, -9)));
    CHECK_STR("Tie", stone_game_iii(INTS(1, 2, 3, 6)));
    CHECK_STR("Alice", stone_game_iii(INTS(1, 2, 3, -1, -2, -3, 7)));
}
