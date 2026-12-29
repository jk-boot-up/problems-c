#include "best_time_to_buy_and_sell_stock_ii.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(7, max_profit(INTS(7, 1, 5, 3, 6, 4)));
}

TEST(increasing) {
    CHECK_INT(4, max_profit(INTS(1, 2, 3, 4, 5)));
}

TEST(decreasing) {
    CHECK_INT(0, max_profit(INTS(7, 6, 4, 3, 1)));
}

int main(void) {
    RUN(example1);
    RUN(increasing);
    RUN(decreasing);
    return test_failures != 0;
}
