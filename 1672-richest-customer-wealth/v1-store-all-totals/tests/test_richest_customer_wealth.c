#include "richest_customer_wealth.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, maximum_wealth(GRID(3, {1, 2, 3}, {3, 2, 1})));
    CHECK_INT(10, maximum_wealth(GRID(2, {1, 5}, {7, 3}, {3, 5})));
    CHECK_INT(17, maximum_wealth(GRID(3, {2, 8, 7}, {7, 1, 3}, {1, 9, 5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
