#include "stone_game_nine.h"
#include "test.h"

TEST(examples) {
    CHECK(stone_game_ix(INTS(2, 1)));
    CHECK(!stone_game_ix(INTS(2)));
    CHECK(!stone_game_ix(INTS(5, 1, 2, 4, 3)));
    CHECK(stone_game_ix(INTS(1, 1, 1, 3)));
    CHECK(!stone_game_ix(INTS(1, 1, 3)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
