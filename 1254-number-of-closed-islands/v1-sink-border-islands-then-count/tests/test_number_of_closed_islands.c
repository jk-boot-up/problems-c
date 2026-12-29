#include "number_of_closed_islands.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, closed_island(GRID(8, {1, 1, 1, 1, 1, 1, 1, 0}, {1, 0, 0, 0, 0, 1, 1, 0}, {1, 0, 1, 0, 1, 1, 1, 0},
                                    {1, 0, 0, 0, 0, 1, 0, 1}, {1, 1, 1, 1, 1, 1, 1, 0})));
    CHECK_INT(1, closed_island(GRID(5, {0, 0, 1, 0, 0}, {0, 1, 0, 1, 0}, {0, 1, 1, 1, 0})));
    CHECK_INT(2, closed_island(GRID(7, {1, 1, 1, 1, 1, 1, 1}, {1, 0, 0, 0, 0, 0, 1}, {1, 0, 1, 1, 1, 0, 1}, {1, 0, 1, 0, 1, 0, 1},
                                    {1, 0, 1, 1, 1, 0, 1}, {1, 0, 0, 0, 0, 0, 1}, {1, 1, 1, 1, 1, 1, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
