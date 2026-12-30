//// h
/*
 * Smashing two stones together leaves one with the difference of their weights (none if it is 0). Returns the smallest
 * possible weight of the last stone, or 0.
 */
int last_stone_weight_ii(const int *stones, int n);
//// v1
static int smallest(const int *stones, int n, int difference) {
    if (n == 0) return difference;
    return imin(smallest(stones + 1, n - 1, difference + stones[0]), smallest(stones + 1, n - 1, abs(difference - stones[0])));
}

int last_stone_weight_ii(const int *stones, int n) { return smallest(stones, n, 0); }
//// v2
int last_stone_weight_ii(const int *stones, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += stones[i];
    int half = total / 2;
    bool *reachable = xcalloc((size_t)half + 1, sizeof *reachable); /* sums of some stones */
    reachable[0] = true;
    for (int i = 0; i < n; i++) {
        for (int sum = half; sum >= stones[i]; sum--) reachable[sum] |= reachable[sum - stones[i]];
    }
    while (!reachable[half]) half--;
    free(reachable);
    return total - 2 * half;
}
//// test
TEST(examples) {
    CHECK_INT(1, last_stone_weight_ii(INTS(2, 7, 4, 1, 8, 1)));
    CHECK_INT(5, last_stone_weight_ii(INTS(31, 26, 33, 21, 40)));
    CHECK_INT(3, last_stone_weight_ii(INTS(3)));
    CHECK_INT(0, last_stone_weight_ii(INTS(4, 4)));
}
