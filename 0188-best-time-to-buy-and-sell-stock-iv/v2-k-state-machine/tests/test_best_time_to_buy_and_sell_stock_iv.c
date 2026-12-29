#include "best_time_to_buy_and_sell_stock_iv.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_profit(2, INTS(2, 4, 1)));
    CHECK_INT(7, max_profit(2, INTS(3, 2, 6, 5, 0, 3)));
}

TEST(limit_binds) {
    CHECK_INT(6, max_profit(1, INTS(1, 3, 1, 7)));
    CHECK_INT(8, max_profit(2, INTS(1, 3, 1, 7)));
}

TEST(large_k) {
    CHECK_INT(8, max_profit(100, INTS(1, 3, 1, 7)));
}

int main(void) {
    RUN(examples);
    RUN(limit_binds);
    RUN(large_k);
    return test_failures != 0;
}
