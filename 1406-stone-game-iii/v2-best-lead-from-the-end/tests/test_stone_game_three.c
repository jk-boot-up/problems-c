#include "stone_game_three.h"
#include "test.h"

TEST(examples) {
    CHECK_STR("Bob", stone_game_iii(INTS(1, 2, 3, 7)));
    CHECK_STR("Alice", stone_game_iii(INTS(1, 2, 3, -9)));
    CHECK_STR("Tie", stone_game_iii(INTS(1, 2, 3, 6)));
    CHECK_STR("Alice", stone_game_iii(INTS(1, 2, 3, -1, -2, -3, 7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
