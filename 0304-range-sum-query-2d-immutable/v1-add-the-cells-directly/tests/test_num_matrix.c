#include "num_matrix.h"
#include "test.h"

TEST(example) {
    int matrix[5][5] = {{3, 0, 1, 4, 2}, {5, 6, 3, 2, 1}, {1, 2, 0, 1, 5}, {4, 1, 0, 1, 7}, {1, 0, 3, 0, 5}};
    NumMatrix *a = num_matrix_create(5, 5, matrix);
    CHECK_INT(8, num_matrix_sum_region(a, 2, 1, 4, 3));
    CHECK_INT(11, num_matrix_sum_region(a, 1, 1, 2, 2));
    CHECK_INT(12, num_matrix_sum_region(a, 1, 2, 2, 4));
    CHECK_INT(3, num_matrix_sum_region(a, 0, 0, 0, 0));
    CHECK_INT(58, num_matrix_sum_region(a, 0, 0, 4, 4));
    num_matrix_free(a);
}

int main(void) {
    RUN(example);
    return test_failures != 0;
}
