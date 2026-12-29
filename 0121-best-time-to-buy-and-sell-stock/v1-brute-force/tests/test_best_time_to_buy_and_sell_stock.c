#include "best_time_to_buy_and_sell_stock.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(5, max_profit(INTS(7, 1, 5, 3, 6, 4)));
}

TEST(decreasing_prices) {
    CHECK_INT(0, max_profit(INTS(7, 6, 4, 3, 1)));
}

TEST(single_day) {
    CHECK_INT(0, max_profit(INTS(3)));
}

int main(void) {
    RUN(example1);
    RUN(decreasing_prices);
    RUN(single_day);
    return test_failures != 0;
}
