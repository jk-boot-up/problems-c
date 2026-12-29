#include "minimum_arrows.h"
#include "test.h"

TEST(overlapping) {
    CHECK_INT(2, find_min_arrow_shots(ROWS(2, {10, 16}, {2, 8}, {1, 6}, {7, 12})));
}

TEST(disjoint) {
    CHECK_INT(4, find_min_arrow_shots(ROWS(2, {1, 2}, {3, 4}, {5, 6}, {7, 8})));
}

TEST(touching) {
    CHECK_INT(2, find_min_arrow_shots(ROWS(2, {1, 2}, {2, 3}, {3, 4}, {4, 5})));
}

TEST(extreme_values) {
    CHECK_INT(2, find_min_arrow_shots(ROWS(2, {-2147483646, -2147483645}, {2147483646, 2147483647})));
}

int main(void) {
    RUN(overlapping);
    RUN(disjoint);
    RUN(touching);
    RUN(extreme_values);
    return test_failures != 0;
}
