#include "flower_game.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, flower_game(3, 2));
    CHECK_INT(0, flower_game(1, 1));
    CHECK_INT(7, flower_game(3, 5));
    CHECK_INT(2000000, flower_game(2000, 2000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
