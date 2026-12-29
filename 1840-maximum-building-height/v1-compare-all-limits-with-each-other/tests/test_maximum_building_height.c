#include "maximum_building_height.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, max_building(5, ROWS(2, {2, 1}, {4, 1})));
    CHECK_INT(5, max_building(6, NULL, 0));
    CHECK_INT(5, max_building(10, ROWS(2, {5, 3}, {2, 5}, {7, 4}, {10, 3})));
    CHECK_INT(999999999, max_building(1000000000, NULL, 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
