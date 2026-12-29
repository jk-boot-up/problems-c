#include "tic_tac_toe_winner.h"
#include "test.h"

TEST(examples) {
    CHECK_STR("A", tictactoe(ROWS(2, {0, 0}, {2, 0}, {1, 1}, {2, 1}, {2, 2})));
    CHECK_STR("B", tictactoe(ROWS(2, {0, 0}, {1, 1}, {0, 1}, {0, 2}, {1, 0}, {2, 0})));
    CHECK_STR("Draw", tictactoe(ROWS(2, {0, 0}, {1, 1}, {2, 0}, {1, 0}, {1, 2}, {2, 1}, {0, 1}, {0, 2}, {2, 2})));
    CHECK_STR("Pending", tictactoe(ROWS(2, {0, 0}, {1, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
