#include "trapping_rain_water_ii.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, trap_rain_water(GRID(6, {1, 4, 3, 1, 3, 2}, {3, 2, 1, 3, 2, 4}, {2, 3, 3, 2, 3, 1})));
    CHECK_INT(10, trap_rain_water(GRID(5, {3, 3, 3, 3, 3}, {3, 2, 2, 2, 3}, {3, 2, 1, 2, 3}, {3, 2, 2, 2, 3}, {3, 3, 3, 3, 3})));
    CHECK_INT(0, trap_rain_water(GRID(2, {1, 2}, {3, 4})));
    CHECK_INT(14, trap_rain_water(GRID(4, {12, 13, 1, 12}, {13, 4, 13, 12}, {13, 8, 10, 12}, {12, 13, 12, 12}, {13, 13, 13, 13})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
