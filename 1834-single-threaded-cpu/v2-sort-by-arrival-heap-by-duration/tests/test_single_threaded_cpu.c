#include "single_threaded_cpu.h"
#include "test.h"

TEST(examples) {
    int order[5];
    get_order(ROWS(2, {1, 2}, {2, 4}, {3, 2}, {4, 1}), order);
    CHECK_ARR(order, 4, 0, 2, 3, 1);
    get_order(ROWS(2, {7, 10}, {7, 12}, {7, 5}, {7, 4}, {7, 2}), order);
    CHECK_ARR(order, 5, 4, 3, 2, 0, 1);
    get_order(ROWS(2, {20, 1}, {1, 2}), order);
    CHECK_ARR(order, 2, 1, 0);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
