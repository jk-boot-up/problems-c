#include "max_points_on_a_line.h"
#include "test.h"

TEST(diagonal) {
    CHECK_INT(3, max_points(ROWS(2, {1, 1}, {2, 2}, {3, 3})));
}

TEST(mixed) {
    CHECK_INT(4, max_points(ROWS(2, {1, 1}, {3, 2}, {5, 3}, {4, 1}, {2, 3}, {1, 4})));
}

TEST(vertical_and_single) {
    CHECK_INT(3, max_points(ROWS(2, {0, 0}, {0, 5}, {0, -3}, {1, 1})));
    CHECK_INT(1, max_points(ROWS(2, {7, 7})));
}

int main(void) {
    RUN(diagonal);
    RUN(mixed);
    RUN(vertical_and_single);
    return test_failures != 0;
}
