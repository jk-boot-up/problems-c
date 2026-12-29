#include "circular_game_winner.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, find_the_winner(5, 2));
    CHECK_INT(1, find_the_winner(6, 5));
    CHECK_INT(1, find_the_winner(1, 1));
    CHECK_INT(7, find_the_winner(7, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
