#include "count_shortest_paths.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, count_paths(7, ROWS(3, {0, 6, 7}, {0, 1, 2}, {1, 2, 3}, {1, 3, 3}, {6, 3, 3}, {3, 5, 1}, {6, 5, 1}, {2, 5, 1},
                                     {0, 4, 5}, {4, 6, 2})));
    CHECK_INT(1, count_paths(2, ROWS(3, {1, 0, 10})));
    CHECK_INT(1, count_paths(1, NULL, 0));
    CHECK_INT(2, count_paths(4, ROWS(3, {0, 1, 1000000000}, {0, 2, 1000000000}, {1, 3, 1000000000}, {2, 3, 1000000000})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
