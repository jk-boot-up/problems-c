#include "max_visible_points.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, visible_points(ROWS(2, {2, 1}, {2, 2}, {3, 3}), 90, 1, 1));
    CHECK_INT(4, visible_points(ROWS(2, {2, 1}, {2, 2}, {3, 4}, {1, 1}), 90, 1, 1));
    CHECK_INT(1, visible_points(ROWS(2, {1, 0}, {2, 1}), 13, 1, 1));
    CHECK_INT(2, visible_points(ROWS(2, {0, 1}, {0, 0}), 60, 1, 1));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
