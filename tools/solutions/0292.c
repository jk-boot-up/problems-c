//// h
/* Two players take 1 to 3 of the n stones in turn; whoever takes the last one wins. Returns whether the first player can win. */
bool can_win_nim(int n);
//// v1
bool can_win_nim(int n) {
    bool one = false, two = true, three = true; /* can the player win with one, two or three stones less? */
    for (; n > 0; n--) {
        bool wins = !one || !two || !three;
        three = two;
        two = one;
        one = wins;
    }
    return one;
}
//// v2
bool can_win_nim(int n) {
    return n % 4 != 0;
}
//// test
TEST(wins) {
    CHECK(can_win_nim(1));
    CHECK(can_win_nim(2));
    CHECK(can_win_nim(3));
    CHECK(!can_win_nim(4));
    CHECK(can_win_nim(5));
    CHECK(!can_win_nim(8));
    CHECK(can_win_nim(20000003));
    CHECK(!can_win_nim(20000000));
}

TEST(matches_game_tree) {
    bool win[60] = {0};
    for (int n = 1; n < 60; n++) {
        for (int k = 1; k <= 3 && k <= n; k++) win[n] |= !win[n - k];
        CHECK_INT(win[n], can_win_nim(n));
    }
}
