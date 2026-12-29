#include "nim_game.h"
#include "test.h"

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

int main(void) {
    RUN(wins);
    RUN(matches_game_tree);
    return test_failures != 0;
}
