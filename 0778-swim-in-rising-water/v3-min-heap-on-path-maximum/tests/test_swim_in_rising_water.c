#include "swim_in_rising_water.h"
#include "test.h"

TEST(examples) {
    int small[][2] = {{0, 2}, {1, 3}};
    CHECK_INT(3, swim_in_water(2, small));
    int spiral[][5] = {{0, 1, 2, 3, 4}, {24, 23, 22, 21, 5}, {12, 13, 14, 15, 16}, {11, 17, 18, 19, 20}, {10, 9, 8, 7, 6}};
    CHECK_INT(16, swim_in_water(5, spiral));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
