#include "unique_paths_three.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, unique_paths_iii(GRID(4, {1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 2, -1})));
    CHECK_INT(4, unique_paths_iii(GRID(4, {1, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 2})));
    CHECK_INT(0, unique_paths_iii(GRID(2, {0, 1}, {2, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
