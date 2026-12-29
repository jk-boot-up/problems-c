#include "detonate_bombs.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(2, maximum_detonation(ROWS(3, {2, 1, 3}, {6, 1, 4})));
    CHECK_INT(1, maximum_detonation(ROWS(3, {1, 1, 5}, {10, 10, 5})));
    CHECK_INT(5, maximum_detonation(ROWS(3, {1, 2, 3}, {2, 3, 1}, {3, 4, 2}, {4, 5, 3}, {5, 6, 4})));
    CHECK_INT(1, maximum_detonation(ROWS(3, {1, 1, 100000}, {100000, 100000, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
