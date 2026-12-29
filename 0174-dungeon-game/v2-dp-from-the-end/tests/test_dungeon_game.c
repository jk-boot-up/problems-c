#include "dungeon_game.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, calculate_minimum_hp(GRID(3, {-2, -3, 3}, {-5, -10, 1}, {10, 30, -5})));
    CHECK_INT(1, calculate_minimum_hp(GRID(1, {0})));
    CHECK_INT(1, calculate_minimum_hp(GRID(1, {100})));
    CHECK_INT(4, calculate_minimum_hp(GRID(2, {-1, -2})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
