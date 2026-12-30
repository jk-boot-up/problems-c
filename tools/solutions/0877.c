//// h
/*
 * Two players take turns to take the first or the last of an even number of piles; the total number of stones is odd.
 * Returns whether the first player gets more stones if both play best.
 */
bool stone_game(const int *piles, int n);
//// v1
bool stone_game(const int *piles, int n) {
    int (*lead)[n] = xmalloc((size_t)n * sizeof *lead); /* lead[i][j]: of the player whose turn it is with piles i to j */
    for (int i = n - 1; i >= 0; i--) {
        lead[i][i] = piles[i];
        for (int j = i + 1; j < n; j++) lead[i][j] = imax(piles[i] - lead[i + 1][j], piles[j] - lead[i][j - 1]);
    }
    bool wins = lead[0][n - 1] > 0;
    free(lead);
    return wins;
}
//// v2
bool stone_game(const int *piles, int n) {
    (void)piles;
    (void)n;
    return true;
}
//// test
TEST(examples) {
    CHECK(stone_game(INTS(5, 3, 4, 5)));
    CHECK(stone_game(INTS(3, 7, 2, 3)));
    CHECK(stone_game(INTS(1, 2)));
}
