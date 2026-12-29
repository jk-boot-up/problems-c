#include "minimum_area_rectangle.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, min_area_rect(ROWS(2, {1, 1}, {1, 3}, {3, 1}, {3, 3}, {2, 2})));
    CHECK_INT(2, min_area_rect(ROWS(2, {1, 1}, {1, 3}, {3, 1}, {3, 3}, {4, 1}, {4, 3})));
    CHECK_INT(0, min_area_rect(ROWS(2, {0, 0}, {1, 1}, {2, 2})));
    CHECK_INT(1600000000, min_area_rect(ROWS(2, {0, 0}, {0, 40000}, {40000, 0}, {40000, 40000})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
