#include "shortest_path_obstacles.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(6, shortest_path(GRID(3, {0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}), 1));
    CHECK_INT(-1, shortest_path(GRID(3, {0, 1, 1}, {1, 1, 1}, {1, 0, 0}), 1));
    CHECK_INT(0, shortest_path(GRID(1, {0}), 1));
    CHECK_INT(10, shortest_path(GRID(3, {0, 0, 0}, {1, 1, 0}, {0, 0, 0}, {0, 1, 1}, {0, 0, 0}), 0));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
