#include "orders_in_backlog.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, get_number_of_backlog_orders(ROWS(3, {10, 5, 0}, {15, 2, 1}, {25, 1, 1}, {30, 4, 0})));
    CHECK_INT(999999984, get_number_of_backlog_orders(ROWS(3, {7, 1000000000, 1}, {15, 3, 0}, {5, 999999995, 0}, {5, 1, 1})));
    CHECK_INT(0, get_number_of_backlog_orders(ROWS(3, {5, 3, 0}, {5, 3, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
