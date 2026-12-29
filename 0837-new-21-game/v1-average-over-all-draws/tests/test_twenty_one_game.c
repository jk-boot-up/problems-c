#include "twenty_one_game.h"
#include "test.h"

TEST(examples) {
    CHECK_NEAR(1.0, new_21_game(10, 1, 10));
    CHECK_NEAR(0.6, new_21_game(6, 1, 10));
    CHECK_NEAR(0.73278, new_21_game(21, 17, 10));
    CHECK_NEAR(1.0, new_21_game(0, 0, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
