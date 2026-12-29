#include "spreading_fire.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(3, maximum_minutes(GRID(7, {0, 2, 0, 0, 0, 0, 0}, {0, 0, 0, 2, 2, 1, 0}, {0, 2, 0, 0, 1, 2, 0},
                                      {0, 0, 2, 2, 2, 0, 2}, {0, 0, 0, 0, 0, 0, 0})));
    CHECK_INT(-1, maximum_minutes(GRID(4, {0, 0, 0, 0}, {0, 1, 2, 0}, {0, 2, 0, 0})));
    CHECK_INT(1000000000, maximum_minutes(GRID(3, {0, 0, 0}, {2, 2, 0}, {1, 2, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
