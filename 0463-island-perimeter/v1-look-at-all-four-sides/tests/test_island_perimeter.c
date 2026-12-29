#include "island_perimeter.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(16, island_perimeter(GRID(4, {0, 1, 0, 0}, {1, 1, 1, 0}, {0, 1, 0, 0}, {1, 1, 0, 0})));
    CHECK_INT(4, island_perimeter(GRID(1, {1})));
    CHECK_INT(4, island_perimeter(GRID(2, {1, 0})));
    CHECK_INT(8, island_perimeter(GRID(2, {1, 1}, {1, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
