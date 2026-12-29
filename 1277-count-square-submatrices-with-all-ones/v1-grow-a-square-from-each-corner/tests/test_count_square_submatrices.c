#include "count_square_submatrices.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(15, count_squares(GRID(4, {0, 1, 1, 1}, {1, 1, 1, 1}, {0, 1, 1, 1})));
    CHECK_INT(7, count_squares(GRID(3, {1, 0, 1}, {1, 1, 0}, {1, 1, 0})));
    CHECK_INT(0, count_squares(GRID(1, {0})));
    CHECK_INT(5, count_squares(GRID(2, {1, 1}, {1, 1})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
