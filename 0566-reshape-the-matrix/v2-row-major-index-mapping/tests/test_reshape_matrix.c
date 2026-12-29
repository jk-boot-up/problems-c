#include "reshape_matrix.h"
#include "test.h"

TEST(examples) {
    int mat[2][2] = {{1, 2}, {3, 4}}, row[1][4], column[4][1], large[2][4];
    CHECK(matrix_reshape(2, 2, mat, 1, 4, row));
    CHECK_GRID(row, 1, 2, 3, 4);
    CHECK(!matrix_reshape(2, 2, mat, 2, 4, large));
    CHECK(matrix_reshape(2, 2, mat, 4, 1, column));
    CHECK_GRID(column, 1, 2, 3, 4);
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
