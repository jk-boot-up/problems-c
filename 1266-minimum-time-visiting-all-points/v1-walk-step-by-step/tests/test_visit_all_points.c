#include "visit_all_points.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(7, min_time_to_visit_all_points(ROWS(2, {1, 1}, {3, 4}, {-1, 0})));
    CHECK_INT(5, min_time_to_visit_all_points(ROWS(2, {3, 2}, {-2, 2})));
    CHECK_INT(0, min_time_to_visit_all_points(ROWS(2, {4, 4})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
