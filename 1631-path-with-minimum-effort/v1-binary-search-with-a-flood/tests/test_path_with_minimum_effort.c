#include "path_with_minimum_effort.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, minimum_effort_path(GRID(3, {1, 2, 2}, {3, 8, 2}, {5, 3, 5})));
    CHECK_INT(1, minimum_effort_path(GRID(3, {1, 2, 3}, {3, 8, 4}, {5, 3, 5})));
    CHECK_INT(0, minimum_effort_path(GRID(5, {1, 2, 1, 1, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 2, 1, 2, 1}, {1, 1, 1, 2, 1})));
    CHECK_INT(0, minimum_effort_path(GRID(1, {5})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
