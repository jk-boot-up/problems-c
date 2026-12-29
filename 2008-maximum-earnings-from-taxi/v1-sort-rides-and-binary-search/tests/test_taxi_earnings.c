#include "taxi_earnings.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, max_taxi_earnings(5, ROWS(3, {2, 5, 4}, {1, 5, 1})));
    CHECK_INT(20, max_taxi_earnings(20, ROWS(3, {1, 6, 1}, {3, 10, 2}, {10, 12, 3}, {11, 12, 2}, {12, 15, 2}, {13, 18, 1})));
    CHECK_INT(6, max_taxi_earnings(4, ROWS(3, {1, 2, 1}, {2, 4, 2}, {1, 4, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
