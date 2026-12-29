#include "number_game.h"
#include "test.h"

TEST(examples) {
    int out[4];
    number_game(INTS(5, 4, 2, 3), out);
    CHECK_ARR(out, 4, 3, 2, 5, 4);
    number_game(INTS(2, 5), out);
    CHECK_ARR(out, 2, 5, 2);
    number_game(INTS(2, 1, 2, 1), out);
    CHECK_ARR(out, 4, 1, 1, 2, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
