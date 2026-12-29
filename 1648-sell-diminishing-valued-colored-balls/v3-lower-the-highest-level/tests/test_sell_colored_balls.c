#include "sell_colored_balls.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(14, max_profit(INTS(2, 5), 4));
    CHECK_INT(19, max_profit(INTS(3, 5), 6));
    CHECK_INT(110, max_profit(INTS(2, 8, 4, 10, 6), 20));
    CHECK_INT(496500, max_profit(INTS(1000000), 1000000));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
