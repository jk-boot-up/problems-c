#include "min_cost_connect_points.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(20, min_cost_connect_points(ROWS(2, {0, 0}, {2, 2}, {3, 10}, {5, 2}, {7, 0})));
    CHECK_INT(18, min_cost_connect_points(ROWS(2, {3, 12}, {-2, 5}, {-4, 1})));
    CHECK_INT(0, min_cost_connect_points(ROWS(2, {0, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
