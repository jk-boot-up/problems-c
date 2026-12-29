#include "max_area_of_island.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(5, max_area_of_island(GRID(5, {0, 0, 1, 0, 0}, {0, 1, 1, 0, 1}, {0, 0, 0, 1, 1}, {1, 1, 0, 1, 1})));
    CHECK_INT(0, max_area_of_island(GRID(3, {0, 0, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
