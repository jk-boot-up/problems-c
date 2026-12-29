#include "maximum_matrix_sum.h"
#include "test.h"

TEST(examples) {
    CHECK_INT(4, max_matrix_sum(GRID(2, {1, -1}, {-1, 1})));
    CHECK_INT(16, max_matrix_sum(GRID(3, {1, 2, 3}, {-1, -2, -3}, {1, 2, 3})));
    CHECK_INT(6, max_matrix_sum(GRID(2, {-1, 0}, {2, 3})));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
