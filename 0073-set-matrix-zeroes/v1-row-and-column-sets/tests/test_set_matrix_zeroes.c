#include "set_matrix_zeroes.h"
#include "test.h"

TEST(centre_zero) {
    int m[][3] = {{1, 1, 1}, {1, 0, 1}, {1, 1, 1}};
    set_zeroes(3, 3, m);
    CHECK_GRID(m, 1, 0, 1, 0, 0, 0, 1, 0, 1);
}

TEST(zeros_in_first_row) {
    int m[][4] = {{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}};
    set_zeroes(3, 4, m);
    CHECK_GRID(m, 0, 0, 0, 0, 0, 4, 5, 0, 0, 3, 1, 0);
}

TEST(zero_in_first_column_only) {
    int m[][2] = {{1, 2}, {0, 3}};
    set_zeroes(2, 2, m);
    CHECK_GRID(m, 0, 2, 0, 0);
}

int main(void) {
    RUN(centre_zero);
    RUN(zeros_in_first_row);
    RUN(zero_in_first_column_only);
    return test_failures != 0;
}
