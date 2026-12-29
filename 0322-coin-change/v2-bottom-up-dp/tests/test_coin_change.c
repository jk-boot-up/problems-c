#include "coin_change.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, coin_change(INTS(1, 2, 5), 11));
    CHECK_INT(-1, coin_change(INTS(2), 3));
    CHECK_INT(0, coin_change(INTS(1), 0));
}

TEST(greedy_fails) {
    CHECK_INT(2, coin_change(INTS(1, 3, 4), 6));
}

TEST(huge_coin) {
    CHECK_INT(1, coin_change(INTS(2147483647, 1), 1));
}

int main(void) {
    RUN(examples);
    RUN(greedy_fails);
    RUN(huge_coin);
    return test_failures != 0;
}
