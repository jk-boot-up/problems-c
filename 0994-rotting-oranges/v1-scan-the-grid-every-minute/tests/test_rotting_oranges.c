#include "rotting_oranges.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, oranges_rotting(GRID(3, {2, 1, 1}, {1, 1, 0}, {0, 1, 1})));
    CHECK_INT(-1, oranges_rotting(GRID(3, {2, 1, 1}, {0, 1, 1}, {1, 0, 1})));
    CHECK_INT(0, oranges_rotting(GRID(2, {0, 2})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
