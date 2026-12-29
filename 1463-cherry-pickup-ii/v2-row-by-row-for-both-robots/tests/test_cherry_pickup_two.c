#include "cherry_pickup_two.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(24, cherry_pickup(GRID(3, {3, 1, 1}, {2, 5, 1}, {1, 5, 5}, {2, 1, 1})));
    CHECK_INT(28, cherry_pickup(GRID(7, {1, 0, 0, 0, 0, 0, 1}, {2, 0, 0, 0, 0, 3, 0}, {2, 0, 9, 0, 0, 0, 0},
                                     {0, 3, 0, 5, 4, 0, 0}, {1, 0, 2, 3, 0, 0, 6})));
    CHECK_INT(2, cherry_pickup(GRID(2, {1, 1}, {0, 0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
