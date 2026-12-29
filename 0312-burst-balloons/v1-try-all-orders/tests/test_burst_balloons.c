#include "burst_balloons.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(167, max_coins(INTS(3, 1, 5, 8)));
    CHECK_INT(10, max_coins(INTS(1, 5)));
    CHECK_INT(7, max_coins(INTS(7)));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
