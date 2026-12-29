#include "path_with_maximum_gold.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(24, get_maximum_gold(GRID(3, {0, 6, 0}, {5, 8, 7}, {0, 9, 0})));
    CHECK_INT(28, get_maximum_gold(GRID(3, {1, 0, 7}, {2, 0, 6}, {3, 4, 5}, {0, 3, 0}, {9, 0, 20})));
    CHECK_INT(0, get_maximum_gold(GRID(1, {0})));
}

TEST(grid_is_restored) {
    int g[3][3] = {{0, 6, 0}, {5, 8, 7}, {0, 9, 0}};
    get_maximum_gold(3, 3, g);
    CHECK_GRID(g, 0, 6, 0, 5, 8, 7, 0, 9, 0);
}

int main(void) {
    RUN(examples);
    RUN(grid_is_restored);
    return test_failures != 0;
}
