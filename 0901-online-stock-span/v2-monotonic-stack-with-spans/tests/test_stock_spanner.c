#include "stock_spanner.h"
#include "test.h"

TEST(example) {
    StockSpanner *s = stock_spanner_create();
    int prices[] = {100, 80, 60, 70, 60, 75, 85}, spans[] = {1, 1, 1, 2, 1, 4, 6};
    for (int i = 0; i < 7; i++) CHECK_INT(spans[i], stock_spanner_next(s, prices[i]));
    stock_spanner_free(s);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
