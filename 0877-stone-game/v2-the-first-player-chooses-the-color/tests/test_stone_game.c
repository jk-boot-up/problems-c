#include "stone_game.h"
#include "test.h"

TEST(examples) {
    CHECK(stone_game(INTS(5, 3, 4, 5)));
    CHECK(stone_game(INTS(3, 7, 2, 3)));
    CHECK(stone_game(INTS(1, 2)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
