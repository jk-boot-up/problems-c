#include "divisor_game.h"
#include "test.h"

TEST(examples) {
    CHECK(divisor_game(2));
    CHECK(!divisor_game(3));
    CHECK(!divisor_game(1));
    CHECK(divisor_game(1000));
    CHECK(!divisor_game(999));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
