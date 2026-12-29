#include "magic_squares.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(1, num_magic_squares_inside(GRID(4, {4, 3, 8, 4}, {9, 5, 1, 9}, {2, 7, 6, 2})));
    CHECK_INT(0, num_magic_squares_inside(GRID(1, {8})));
    CHECK_INT(0, num_magic_squares_inside(GRID(3, {5, 5, 5}, {5, 5, 5}, {5, 5, 5})));
    CHECK_INT(1, num_magic_squares_inside(GRID(3, {8, 1, 6}, {3, 5, 7}, {4, 9, 2})));
    CHECK_INT(0, num_magic_squares_inside(GRID(3, {1, 8, 3}, {6, 5, 4}, {7, 2, 9})));
    CHECK_INT(0, num_magic_squares_inside(GRID(3, {10, 3, 2}, {13, 5, 7}, {4, 9, 12})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
