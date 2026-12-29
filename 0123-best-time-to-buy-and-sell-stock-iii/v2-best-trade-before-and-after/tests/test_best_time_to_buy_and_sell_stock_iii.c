#include "best_time_to_buy_and_sell_stock_iii.h"
#include "test.h"

TEST(two_trades) {
    CHECK_INT(6, max_profit(INTS(3, 3, 5, 0, 0, 3, 1, 4)));
}

TEST(one_trade_enough) {
    CHECK_INT(4, max_profit(INTS(1, 2, 3, 4, 5)));
}

TEST(none) {
    CHECK_INT(0, max_profit(INTS(7, 6, 4, 3, 1)));
    CHECK_INT(0, max_profit(INTS(1)));
}

int main(void) {
    RUN(two_trades);
    RUN(one_trade_enough);
    RUN(none);
    return test_failures != 0;
}
