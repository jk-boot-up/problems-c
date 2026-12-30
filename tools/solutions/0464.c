//// h
/*
 * Two players take turns to choose one of the numbers from 1 to max_choosable <= 20, each only once; who first brings the
 * sum to at least the desired total wins. Returns whether the first player can force a win.
 */
bool can_i_win(int max_choosable, int desired_total);
//// v1
/* Returns whether the player whose turn it is wins if this much is missing. */
static bool wins(bool *used, int max, int missing) {
    for (int x = max; x > 0; x--) {
        if (used[x]) continue;
        if (x >= missing) return true;
        used[x] = true;
        bool win = !wins(used, max, missing - x);
        used[x] = false;
        if (win) return true;
    }
    return false;
}

bool can_i_win(int max_choosable, int desired_total) {
    bool used[21] = {false};
    if (desired_total <= 0) return true;
    return max_choosable * (max_choosable + 1) / 2 >= desired_total && wins(used, max_choosable, desired_total);
}
//// v2
typedef enum { UNKNOWN, WON, LOST } Result;

static bool wins(Result *memo, int used, int max, int missing) {
    if (memo[used] != UNKNOWN) return memo[used] == WON;
    bool win = false;
    for (int x = max; x > 0 && !win; x--) {
        int bit = 1 << (x - 1);
        if ((used & bit) == 0) win = x >= missing || !wins(memo, used | bit, max, missing - x);
    }
    memo[used] = win ? WON : LOST;
    return win;
}

bool can_i_win(int max_choosable, int desired_total) {
    if (desired_total <= 0) return true;
    if (max_choosable * (max_choosable + 1) / 2 < desired_total) return false;
    Result *memo = xcalloc((size_t)1 << max_choosable, sizeof *memo); /* for each set of used numbers */
    bool win = wins(memo, 0, max_choosable, desired_total);
    free(memo);
    return win;
}
//// test
TEST(examples) {
    CHECK(!can_i_win(10, 11));
    CHECK(can_i_win(10, 0));
    CHECK(can_i_win(10, 1));
    CHECK(!can_i_win(4, 11));
    CHECK(can_i_win(4, 6));
    CHECK(!can_i_win(5, 16));
}
