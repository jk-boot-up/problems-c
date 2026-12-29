#include "matrix_diagonal_sum.h"
#include "test.h"

TEST(examples) {
    int one[3][3] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}}, single[1][1] = {{5}};
    int ones[4][4] = {{1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}, {1, 1, 1, 1}};
    CHECK_INT(25, diagonal_sum(3, one));
    CHECK_INT(8, diagonal_sum(4, ones));
    CHECK_INT(5, diagonal_sum(1, single));
}

int main(void) {
    RUN(examples);
    return test_failures != 0;
}
