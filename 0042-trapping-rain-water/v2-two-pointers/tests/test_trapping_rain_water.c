#include "trapping_rain_water.h"
#include "test.h"

TEST(example1) {
    CHECK_INT(6, trap(INTS(0, 1, 0, 2, 1, 0, 1, 3, 2, 1, 2, 1)));
}

TEST(example2) {
    CHECK_INT(9, trap(INTS(4, 2, 0, 3, 2, 5)));
}

TEST(no_walls) {
    CHECK_INT(0, trap(INTS(1, 2, 3)));
}

int main(void) {
    RUN(example1);
    RUN(example2);
    RUN(no_walls);
    return test_failures != 0;
}
