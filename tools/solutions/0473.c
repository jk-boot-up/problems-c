//// h
/* Returns whether the n sticks (up to 15), all of them and none broken, can form a square. */
bool makesquare(const int *matchsticks, int n);
//// v1
/* Places the sticks from index i down to 0. */
static bool place(const int *sticks, int i, int sides[4], int length) {
    if (i < 0) return true; /* the total fits, so all sides are full */
    for (int s = 0; s < 4; s++) {
        bool same_as_before = false;
        for (int p = 0; p < s; p++) same_as_before |= sides[p] == sides[s];
        if (same_as_before || sides[s] + sticks[i] > length) continue;
        sides[s] += sticks[i];
        if (place(sticks, i - 1, sides, length)) return true;
        sides[s] -= sticks[i];
    }
    return false;
}

bool makesquare(const int *matchsticks, int n) {
    int total = 0, sides[4] = {0};
    for (int i = 0; i < n; i++) total += matchsticks[i];
    if (total % 4 != 0) return false;
    int *sorted = copy_ints(matchsticks, n);
    sort_ints(sorted, n);
    bool possible = place(sorted, n - 1, sides, total / 4);
    free(sorted);
    return possible;
}
//// v2
bool makesquare(const int *matchsticks, int n) {
    int total = 0;
    for (int i = 0; i < n; i++) total += matchsticks[i];
    if (total % 4 != 0) return false;
    int side = total / 4, size = 1 << n;
    int *filled = xmalloc((size_t)size * sizeof *filled); /* length of the side in work for each set of sticks, or -1 */
    for (int mask = 0; mask < size; mask++) filled[mask] = -1;
    filled[0] = 0;
    for (int mask = 0; mask < size; mask++) {
        if (filled[mask] < 0) continue;
        for (int i = 0; i < n; i++) {
            if ((mask >> i & 1) == 1 || filled[mask] + matchsticks[i] > side) continue;
            filled[mask | 1 << i] = (filled[mask] + matchsticks[i]) % side;
        }
    }
    bool possible = filled[size - 1] == 0;
    free(filled);
    return possible;
}
//// test
TEST(examples) {
    CHECK(makesquare(INTS(1, 1, 2, 2, 2)));
    CHECK(!makesquare(INTS(3, 3, 3, 3, 4)));
    CHECK(!makesquare(INTS(1, 2, 3)));
    CHECK(makesquare(INTS(5, 5, 5, 5, 4, 4, 4, 4, 3, 3, 3, 3)));
}
