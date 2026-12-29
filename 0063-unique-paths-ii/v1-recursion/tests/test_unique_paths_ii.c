#include "unique_paths_ii.h"
#include "test.h"

TEST(centre_obstacle) {
    CHECK_INT(2, unique_paths_with_obstacles(GRID(3, {0, 0, 0}, {0, 1, 0}, {0, 0, 0})));
}

TEST(blocked_start) {
    CHECK_INT(0, unique_paths_with_obstacles(GRID(1, {1})));
}

TEST(column) {
    CHECK_INT(1, unique_paths_with_obstacles(GRID(2, {0, 1}, {0, 0})));
}

int main(void) {
    RUN(centre_obstacle);
    RUN(blocked_start);
    RUN(column);
    return test_failures != 0;
}
