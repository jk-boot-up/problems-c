#include "robot_money.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(8, maximum_amount(GRID(3, {0, 1, -1}, {1, -2, 3}, {2, -3, 4})));
    CHECK_INT(40, maximum_amount(GRID(3, {10, 10, 10}, {10, 10, 10})));
    CHECK_INT(0, maximum_amount(GRID(1, {-5})));
    CHECK_INT(-3, maximum_amount(GRID(3, {-5, -3, -4})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
