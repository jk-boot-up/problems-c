#include "area_covering_ones.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, minimum_area(GRID(3, {0, 1, 0}, {1, 0, 1})));
    CHECK_INT(1, minimum_area(GRID(2, {1, 0}, {0, 0})));
    CHECK_INT(4, minimum_area(GRID(4, {0, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
