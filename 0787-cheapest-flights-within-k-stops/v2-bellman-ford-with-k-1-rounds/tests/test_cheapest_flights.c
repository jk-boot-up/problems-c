#include "cheapest_flights.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(700, find_cheapest_price(
        4, ROWS(3, {0, 1, 100}, {1, 2, 100}, {2, 0, 100}, {1, 3, 600}, {2, 3, 200}), 0, 3, 1));
    CHECK_INT(200, find_cheapest_price(3, ROWS(3, {0, 1, 100}, {1, 2, 100}, {0, 2, 500}), 0, 2, 1));
    CHECK_INT(500, find_cheapest_price(3, ROWS(3, {0, 1, 100}, {1, 2, 100}, {0, 2, 500}), 0, 2, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
