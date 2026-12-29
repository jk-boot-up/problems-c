#include "largest_rearranged_submatrix.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, largest_submatrix(GRID(3, {0, 0, 1}, {1, 1, 1}, {1, 0, 1})));
    CHECK_INT(3, largest_submatrix(GRID(5, {1, 0, 1, 0, 1})));
    CHECK_INT(2, largest_submatrix(GRID(3, {1, 1, 0}, {1, 0, 1})));
    CHECK_INT(0, largest_submatrix(GRID(1, {0})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
