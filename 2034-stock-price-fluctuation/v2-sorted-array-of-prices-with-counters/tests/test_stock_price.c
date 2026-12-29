#include "stock_price.h"
#include "util.h"
#include "test.h"

TEST(examples) {
    StockPrice *s = stock_price_create();
    stock_price_update(s, 1, 10);
    stock_price_update(s, 2, 5);
    CHECK_INT(5, stock_price_current(s));
    CHECK_INT(10, stock_price_maximum(s));
    stock_price_update(s, 1, 3);
    CHECK_INT(5, stock_price_maximum(s));
    stock_price_update(s, 4, 2);
    CHECK_INT(2, stock_price_minimum(s));
    stock_price_update(s, 4, 5);
    stock_price_update(s, 2, 4);
    CHECK_INT(5, stock_price_current(s));
    CHECK_INT(5, stock_price_maximum(s));
    CHECK_INT(3, stock_price_minimum(s));
    stock_price_free(s);
}

TEST(matches_scan) {
    StockPrice *s = stock_price_create();
    int price[41] = {0}, latest = 0;
    unsigned seed = 4;
    for (int i = 0; i < 1000; i++) {
        seed = seed * 1103515245u + 12345u;
        int time = 1 + (int)(seed / 65536 % 40);
        price[time] = 1 + (int)(seed / 4194304 % 100);
        latest = imax(latest, time);
        stock_price_update(s, time, price[time]);
        int min = 1000, max = 0;
        for (int t = 1; t <= 40; t++) {
            max = imax(max, price[t]);
            if (price[t] > 0) min = imin(min, price[t]);
        }
        CHECK_INT(price[latest], stock_price_current(s));
        CHECK_INT(max, stock_price_maximum(s));
        CHECK_INT(min, stock_price_minimum(s));
    }
    stock_price_free(s);
}

int main(void) {
    RUN(examples);
    RUN(matches_scan);
    return test_failures != 0;
}
