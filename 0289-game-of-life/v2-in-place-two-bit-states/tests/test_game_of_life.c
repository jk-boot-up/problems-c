#include "game_of_life.h"
#include "test.h"

TEST(glider) {
    int b[][3] = {{0, 1, 0}, {0, 0, 1}, {1, 1, 1}, {0, 0, 0}};
    game_of_life(4, 3, b);
    CHECK_GRID(b, 0, 0, 0, 1, 0, 1, 0, 1, 1, 0, 1, 0);
}

TEST(block) {
    int b[][2] = {{1, 1}, {1, 0}};
    game_of_life(2, 2, b);
    CHECK_GRID(b, 1, 1, 1, 1);
}

TEST(blinker) {
    int b[][3] = {{0, 0, 0}, {1, 1, 1}, {0, 0, 0}};
    game_of_life(3, 3, b);
    CHECK_GRID(b, 0, 1, 0, 0, 1, 0, 0, 1, 0);
}

int main(void) {
    RUN(glider);
    RUN(block);
    RUN(blinker);
    return test_failures != 0;
}
