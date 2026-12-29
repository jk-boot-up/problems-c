#include "zero_one_matrix.h"
#include "test.h"

TEST(examples) {
    int d[3][3], row[1][5];
    update_matrix(GRID(3, {0, 0, 0}, {0, 1, 0}, {0, 0, 0}), d);
    CHECK_GRID(d, 0, 0, 0, 0, 1, 0, 0, 0, 0);
    update_matrix(GRID(3, {0, 0, 0}, {0, 1, 0}, {1, 1, 1}), d);
    CHECK_GRID(d, 0, 0, 0, 0, 1, 0, 1, 2, 1);
    update_matrix(GRID(5, {1, 1, 1, 1, 0}), row);
    CHECK_GRID(row, 4, 3, 2, 1, 0);
    update_matrix(GRID(3, {1, 1, 1}, {1, 0, 1}, {1, 1, 1}), d);
    CHECK_GRID(d, 2, 1, 2, 1, 0, 1, 2, 1, 2);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
